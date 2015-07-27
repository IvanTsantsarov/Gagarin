#include "statistics.h"

#include "tools/qcustomplot.h"
#include "tools/commongui.h"
#include "plot.h"
#include "tools/sql.h"
#include "globals.h"


Statistics::Statistics(QWidget* plotWidget)
{
    mPlot = new Plot(plotWidget);
}

Statistics::~Statistics()
{

}

void Statistics::showPlotLegend(bool isVisible)
{
    mPlot->showLegend( isVisible );
}

bool Statistics::plotWorkersProductivityBars(const QList<int> idList, const QDateTime from, const QDateTime to, const QStringList names, bool isLegend)
{
    QList< QVector<double> > ampl;
    QVector<double> vals0;
    QVector<double> vals1;
    QVector<double> vals2;
    QVector<double> vals3;


    foreach(int id_worker, idList )
    {
        SqlResult rProduction = gpSql->queryFast( QString("SELECT SUM(quantity_out), SUM(waste_out), SUM(waste_recycled), SUM(control) FROM production WHERE id_worker = %1 AND dt >= ? AND dt <= ?").arg(id_worker),
                                                  Sql::ARGS2(from, to) );
        if( rProduction.isError())
        {
            CommonGUI::showError("Грешка при достъпа до базата данни!");
            return false;
        }

        vals0.append(rProduction.byIndex(0).toDouble());
        vals1.append(rProduction.byIndex(1).toDouble());
        vals2.append(rProduction.byIndex(2).toDouble());
        vals3.append(rProduction.byIndex(3).toDouble());
    }

    ampl.append(vals0);
    ampl.append(vals1);
    ampl.append(vals2);
    ampl.append(vals3);

    QList<QBrush> brushes;
    QList<QPen> pens;

    brushes.append(QColor(0, 180, 0, 50));
    pens.append(QColor(0, 100, 0));

    brushes.append(QColor(255, 0, 0, 50));
    pens.append(QColor(255, 0, 0));

    brushes.append(QColor(180, 00, 120, 50));
    pens.append(QColor(180, 00, 120));

    brushes.append(QColor(220, 160, 0, 50));
    pens.append(QColor(220, 160, 0));

    return mPlot->drawBarsGroups( ampl, idList.count(), 0.08f, brushes, pens, QString("Произведено|Загуби|Макалатури|Контролни").split('|'), names, isLegend );
}

bool Statistics::plotWorkersProductivityTrend(const QList<int> idList, const QDateTime from, const QDateTime to, const QStringList names, bool isLegend)
{
    QList< QVector<double> > data;
    QVector<double> vals0;
    QVector<double> vals1;
    QVector<double> vals2;
    QVector<double> vals3;


    foreach(int id_worker, idList )
    {
        SqlResult rProduction = gpSql->queryFast( QString("SELECT quantity_out, waste_out, waste_recycled, control FROM production WHERE id_worker = %1 AND dt >= ? AND dt <= ?").arg(id_worker),
                                                  Sql::ARGS2(from, to) );
        if( rProduction.isError())
        {
            CommonGUI::showError("Грешка при достъпа до базата данни!");
            return false;
        }

        vals0.append(rProduction.byIndex(0).toDouble());
        vals1.append(rProduction.byIndex(1).toDouble());
        vals2.append(rProduction.byIndex(2).toDouble());
        vals3.append(rProduction.byIndex(3).toDouble());
    }

    data.append(vals0);
    data.append(vals1);
    data.append(vals2);
    data.append(vals3);

    QList<QPen> pens;

    pens.append(QColor(0, 100, 0));
    pens.append(QColor(255, 0, 0));
    pens.append(QColor(180, 00, 120));
    pens.append(QColor(220, 160, 0));

    return mPlot->drawTrends(data, pens, names, isLegend );
}

