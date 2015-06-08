#include <QDateTime>
#include <QTableWidget>
#include "sqltools.h"
#include "mainwindow.h"
#include "tools/sql.h"
#include "tools/commongui.h"

SqlTools::SqlTools(Sql &sql) :
    mSql(sql)
{

}

SqlTools::~SqlTools()
{

}
/*
bool SqlTools::log(Event e, int id_extra, QString desc)
{
    if( !gpSql || !gpMainWindow)
        return false;

   SqlResult r = mSql.queryFast("INSERT INTO log(id_event, id_worker, id_machine, id_extra, dt, \"desc\") VALUES( ?, ?, ?, ?, ?, ?)",
                                  Sql::ARGS6(e, gpMainWindow->getWorkerId(), gpMainWindow->getMachineId(), id_extra, QDateTime::currentDateTime(),desc), false );
   return !r.isError();
}

int SqlTools::production(bool isSummary, int circulation, float waste_in, float waste_out, float waste_recycled, float control, float quantity_in, float quantity_out, int ctrlMessage)
{
    if( !gpSql || !gpMainWindow)
        return false;

    mSql.transactionStart("On new production");
    SqlResult r = mSql.queryFast("INSERT INTO production(dt, id_task, id_worker, summary, circulacion, waste_in, waste_out, waste_recycled, control, quantity_in, quantity_out, ctrl_msg) VALUES( now(), ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?) RETURNING id",
                                  Sql::ARGS11( gpMainWindow->getTaskId(), gpMainWindow->getMachineId(), isSummary, circulation, waste_in, waste_out, waste_recycled, control, quantity_in, quantity_out, ctrlMessage ) );

   if( r.isError() )
   {
       mSql.transactionRollback("on new production");
       return -1;
   }

   int id_production = r.byIndex(0).toInt();

   if( !isSummary)
   {
        r = mSql.queryFast("UPDATE task SET remains = remains - ?", Sql::ARGS1(quantity_out), false);
        if( r.isError())
        {
            mSql.transactionRollback("On new production");
            return -1;
        }
   }

   mSql.transactionCommit("On new production");

   return id_production;
}
*/

int SqlTools::tableFill(QTableWidget *table, QString strQuery, QVariantList args, int dataValuesCount, bool isFormat )
{
    QSqlQuery q = gpSql->query(strQuery, args, true);
    return CommonGUI::tableFill(table, q, dataValuesCount, NULL, isFormat);
}

