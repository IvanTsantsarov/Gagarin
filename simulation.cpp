#include "simulation.h"
#include "globals.h"
#include "dialogprogress.h"
#include <math.h>

Simulation::Simulation()
{
}

Simulation::~Simulation()
{
}


float Simulation::getRandomValue(float minValue, int maxValue)
{
    return minValue + (maxValue - minValue) * (float)rand() * (1.0f / (float)RAND_MAX);
}

int Simulation::getRandomIndex(int minIndex, int maxIndex)
{
    return round( getRandomValue(minIndex, maxIndex) );
}

float Simulation::getValueWithDeviation(float value, float deviationPercents)
{
    float deviation = deviationPercents * 0.01f;
    return getRandomValue( value - deviation, value + deviation );
}

int Simulation::getCountWithDeviation(int count, float deviationPercents)
{
    return round( getValueWithDeviation(count, deviationPercents) );
}

bool Simulation::getRandomEvent(float percentSuccess)
{
    return percentSuccess > getRandomValue(0.0f, 100.0f);
}

QDateTime Simulation::incDT(QDateTime& dt, int seconds, float deviationPercents)
{
    return dt.addSecs(getCountWithDeviation(seconds, deviationPercents));
}

bool Simulation::incCurrentDT(int seconds, float deviationPercents)
{
    mDateTime = incDT(mDateTime, seconds, deviationPercents);
    return mDateTime.isValid();
}

SqlResult Simulation::getRandomRow(const QString tableName, const QString conditions)
{
    SqlResult r = gpSql->queryFast( QString("SELECT COUNT(id) FROM %1").arg(tableName));
    int count = r.byIndex().toInt();
    int index = getRandomIndex(1, count);
    QString addConditions = conditions.isEmpty() ? QString():  QString(" AND %1 ").arg(conditions);
    SqlResult r2 = gpSql->queryFast( QString("SELECT * FROM %1 WHERE id = %2%3").arg(tableName).arg(index).arg(addConditions ) );
    return r2;
}

bool Simulation::log(Event e, int id_extra, QString desc)
{
    if( !gpSql )
        return false;

   SqlResult r = gpSql->queryFast("INSERT INTO log(id_event, id_worker, id_machine, id_extra, dt, \"desc\") VALUES( ?, ?, ?, ?, ?, ?)",
                                  Sql::ARGS6(e, mWorkerId, mMachineId, id_extra, mDateTime,desc), false );
   return !r.isError();
}



int Simulation::production(bool isSummary, int circulation, float waste_in, float waste_out, float waste_recycled, float control, float quantity_in, float quantity_out, int ctrlMessage)
{
    if( !gpSql )
        return false;

    gpSql->transactionStart("On new production");
    SqlResult r = gpSql->queryFast("INSERT INTO production(dt, id_task, id_worker, summary, circulacion, waste_in, waste_out, waste_recycled, control, quantity_in, quantity_out, ctrl_msg) VALUES( ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?) RETURNING id",
                                  Sql::ARGS12( mDateTime, mTaskId, mWorkerId, isSummary, circulation, waste_in, waste_out, waste_recycled, control, quantity_in, quantity_out, ctrlMessage ) );

   if( r.isError() )
   {
       gpSql->transactionRollback("on new production");
       return -1;
   }

   int id_production = r.byIndex(0).toInt();
   r.getQuery().finish();

   if( !isSummary)
   {
        r = gpSql->queryFast("UPDATE task SET remains = remains - ? WHERE id = ? RETURNING remains", Sql::ARGS2(quantity_out, mTaskId));
        if( r.isError())
        {
            gpSql->transactionRollback("On new production");
            return -1;
        }

        mRemains = r.byName("remains").toFloat();

        r.getQuery().finish();
   }

   gpSql->transactionCommit("On new production");

   return id_production;
}


int Simulation::generateTasks(const int id_machine, const QDateTime dt, const QDateTime dt_exped)
{

    int tasksCount = dt.daysTo(dt_exped) * 4;

    bool isCancel = false;
    DialogProgress dlgProgress;
    dlgProgress.run("Генериране на задачи...", tasksCount, &isCancel);

    gpSql->transactionStart("Generating tasks");
    for( int taskIndex = 0; taskIndex < tasksCount; taskIndex ++)
    {
        // Generate task
        int id_client = getRandomRow("client").byName("id").toInt();
        int id_material= getRandomRow("material").byName("id").toInt();
        float quantity = getRandomValue(10, 40) * 10000;

        QString cmd =  QString(
                    "INSERT INTO task(id_client, id_material, id_machine, quantity, remains, circulacions, status, product, id_product_type, id_package_type, note, dt, dt_exped, op_prev, op_next) "
                    "VALUES('%1','%2', '%3', '%4', '%4','1', '1', 'Тестова задача %5', '1', '2', '<Забележка>', ?, ?, '0', '0' )" )
                .arg(id_client).arg(id_material).arg(id_machine).arg(quantity).arg(taskIndex);


        SqlResult r = gpSql->queryFast(cmd, Sql::ARGS2(dt, dt_exped) );
        if( r.isError() )
        {
            dlgProgress.close();
            gpSql->transactionRollback("Generating tasks");
            return 0;
        }

        dlgProgress.inc();

        if( isCancel)
        {
            dlgProgress.close();
            gpSql->transactionRollback("Generating tasks");
            return 0;
        }
    }

    gpSql->transactionCommit("Generating tasks");

    return tasksCount;
}


bool Simulation::run(const int id_machine, const QDateTime from, const QDateTime to)
{
    mDateTime = from;

    // generate some tasks
    if( !generateTasks(id_machine, from.addDays(-1), to.addDays(1)))
        return false;

    // get workers count on this machine
    SqlResult rWorkers = gpSql->queryFast("SELECT id FROM worker WHERE ? = ANY(machines)", Sql::ARGS1(id_machine));
    if( rWorkers.isError())
        return false;
    int workersCount = rWorkers.rowsCount();
    int workerIndex = 0;
    mWorkerId = rWorkers.byIndex(0, workerIndex).toInt();

    QDateTime dtLogin = mDateTime;

    if( !log(eLogin))
        return false;

    bool isCancel = false;
    DialogProgress dlgProgress;
    QString machineName = gpSql->queryFast( QString("SELECT \"name\" FROM machine WHERE id = %1").arg(id_machine) ).byIndex(0).toString();
    dlgProgress.run(QString("Генериране на производство за: %1").arg(machineName), hour2sec(8), &isCancel);
    QDateTime dtStartGeneration = mDateTime;

    float workerRang = getRandomValue();
    float workerRangInv = 1.0f/workerRang;

    while(mDateTime < to)
    {
        // check for end-of-the-shift time (8 hours)
        if( dtLogin.secsTo(mDateTime) > hour2sec(8) )
        {
            if( !log(eLogout))
                return false;

            // wait for next worker to login
            incCurrentDTMinutes(20, 50);

            workerIndex ++;
            if(  workerIndex >= workersCount )
                workerIndex = 0;

            mWorkerId = rWorkers.byIndex(0, workerIndex).toInt();

            if( !log(eLogin))
                return false;
            dtLogin = mDateTime;
            workerRang = getRandomValue();
            workerRangInv = 1.0f/workerRang;
        }

        // increment time for choice
        incCurrentDTMinutes(3, 50);

        // take a task
        SqlResult rTask = getRandomRow("task", "status = 1");
        if( rTask.isError())
            return false;

        mTaskId = rTask.byName("id").toInt();

        dlgProgress.setVal(dtStartGeneration.secsTo(mDateTime), QString("Работник %1, Задача %2").arg(mWorkerId).arg(mTaskId) );

        if( !log(eTaskAssigned, mTaskId))
            return false;

        // increment time for pressing preparation
        incCurrentDTMinutes(1, 50);

        if( !log(ePreparationStart))
            return false;

        // increment time for processing preparation end
        incCurrentDTHours(workerRang * 4, 50);

        if( !log(ePreparationEnd))
            return false;

        mRemains = rTask.byName("remains").toFloat();
        float quantity = rTask.byName("quantity").toFloat();

        int productionPackage = quantity / getRandomValue(10, 30);

        int controlMsg = getRandomIndex(1000, 9999);

        float waste_in_all = 0.0f;
        float waste_out_all = 0.0f;
        float waste_control_all = 0.0f;

        float produced_all = 0.0f;


        // do production
        while( mRemains > 0 )
        {
            // wait for package of production to occur
            incCurrentDTMinutes(15, 10);

            float produced = productionPackage;
            if( produced > mRemains)
                produced = mRemains;

            float waste_in = produced * getRandomValue(workerRang*0.01f, workerRang*0.02f);
            float waste_out = produced * getRandomValue(workerRang*0.01f, workerRang*0.02f);
            float waste_control = produced * getRandomValue(workerRang*0.01f, workerRang*0.02f);

            waste_in_all += waste_in;
            waste_out_all += waste_out;
            waste_control += waste_control;

            float producedOut = produced - waste_in;
            produced_all += produced;
            production(false, 1, waste_in, waste_out, 0, waste_control, produced, producedOut, controlMsg );

            // check for interrupt
            if( getRandomEvent(workerRang) )
            {
                log(eInterruptStart);
                incCurrentDTHours(workerRang * 2, 50);
                log(eInterruptEnd, 0, "<Тестово прекъсване>");
            }

            dlgProgress.setVal(dtStartGeneration.secsTo(mDateTime));

            if( isCancel)
                return false;
        }

        float waste_recycled =  workerRangInv * quantity * getRandomValue(0.01f, 0.02f);

        float produced_out = produced_all - waste_in_all - waste_out_all - waste_control_all - waste_recycled;
        production(true, 1, waste_in_all, waste_out_all , waste_recycled, waste_control_all, produced_all, produced_out, controlMsg);

        SqlResult rTaskFinished = gpSql->queryFast("UPDATE task SET status = 4 WHERE id = ?", Sql::ARGS1(mTaskId));
        if( rTaskFinished.isError())
            return false;

        if( !log(eTaskFinished, mTaskId) )
            return false;

    }

    return true;
}

