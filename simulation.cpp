#include "simulation.h"
#include "tools/sql.h"
#include "globals.h"
#include "tools/qcustomplot.h"

Simulation::Simulation(QWidget *parentWidget)
{
    mPlot = new QCustomPlot(parentWidget);
    parentWidget->layout()->addWidget(mPlot);
}


bool Simulation::log(Event e, int id_extra, QString desc)
{
    if( !gpSql )
        return false;

   SqlResult r = gpSql->queryFast("INSERT INTO log(id_event, id_worker, id_machine, id_extra, dt, \"desc\") VALUES( ?, ?, ?, ?, ?, ?)",
                                  Sql::ARGS6(e, mWorkerId, mMachineId, id_extra, QDateTime::currentDateTime(),desc), false );
   return !r.isError();
}

int Simulation::production(bool isSummary, int circulation, float waste_in, float waste_out, float waste_recycled, float control, float quantity_in, float quantity_out, int ctrlMessage)
{
    if( !gpSql )
        return false;

    gpSql->transactionStart("On new production");
    SqlResult r = gpSql->queryFast("INSERT INTO production(dt, id_task, id_worker, summary, circulacion, waste_in, waste_out, waste_recycled, control, quantity_in, quantity_out, ctrl_msg) VALUES( now(), ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?) RETURNING id",
                                  Sql::ARGS11( mTaskId, mMachineId, isSummary, circulation, waste_in, waste_out, waste_recycled, control, quantity_in, quantity_out, ctrlMessage ) );

   if( r.isError() )
   {
       gpSql->transactionRollback("on new production");
       return -1;
   }

   int id_production = r.byIndex(0).toInt();

   if( !isSummary)
   {
        r = gpSql->queryFast("UPDATE task SET remains = remains - ?", Sql::ARGS1(quantity_out), false);
        if( r.isError())
        {
            gpSql->transactionRollback("On new production");
            return -1;
        }
   }

   gpSql->transactionCommit("On new production");

   return id_production;
}





Simulation::~Simulation()
{
    delete mPlot;
    mPlot = NULL;
}

bool Simulation::run(const int machineId, const QDateTime from, const QDateTime to)
{
    QVector<double> x(101), y(101); // initialize with entries 0..100
    for (int i=0; i<101; ++i)
    {
      x[i] = i/50.0 - 1; // x goes from -1 to 1
      y[i] = x[i]*x[i]; // let's plot a quadratic function
    }
    // create graph and assign data to it:
    mPlot->addGraph();

    mPlot->graph(0)->setBrush(QColor(100, 0, 0));
    mPlot->graph(0)->setPen(QColor(255, 100, 100));

    mPlot->graph(0)->setData(x, y);
    // give the axes some labels:
    mPlot->xAxis->setLabel("x");
    mPlot->yAxis->setLabel("y");
    // set axes ranges, so we see all data:
    mPlot->xAxis->setRange(-1, 1);
    mPlot->yAxis->setRange(0, 1);
    mPlot->replot();



    QCPBars *myBars = new QCPBars(mPlot->xAxis, mPlot->yAxis);
    mPlot->addPlottable(myBars);
    // now we can modify properties of myBars:
    myBars->setName("Bars Series 1");
    QVector<double> keyData;
    QVector<double> valueData;
    keyData << 0.1 << 0.2 << 0.3;
    valueData << 0.2 << 0.4 << 0.8;
    myBars->setData(keyData, valueData);
    mPlot->rescaleAxes();
    mPlot->replot();

    return true;
}

