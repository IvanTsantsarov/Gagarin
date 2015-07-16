#include <QVector>

#include "plot.h"
#include "tools/sql.h"
#include "tools/qcustomplot.h"


Plot::Plot(QWidget *parentWidget) : mParentWidget(parentWidget)
{
    mPlot = NULL;
}

Plot::~Plot()
{
    if( mPlot )
        delete mPlot;
}

bool Plot::drawBarsGroups(QList< QVector<double> >* ampl, int columsCount, float width, const QList<QBrush> &brushes, const QList<QPen> &pens, QStringList names)
{
    if( mPlot )
        delete mPlot;

    mPlot = new QCustomPlot(mParentWidget);
    mParentWidget->layout()->addWidget(mPlot);

    QCPBars *bars = new QCPBars(mPlot->xAxis, mPlot->yAxis);
    mPlot->addPlottable(bars);
    bars->setName("Производителност");

    QVector<double> datax;


    int groupsCount = ampl->length();
    for( int g = 1; g <= groupsCount; g ++)
        datax.append(g);

    QCPBarsGroup *barsGroup = new QCPBarsGroup(mPlot);
    //mPlot->addPlottable(barsGroup);

    for( int c = 0; c < columsCount; c ++)
    {
        QCPBars *bars = new QCPBars(mPlot->xAxis, mPlot->yAxis);
        mPlot->addPlottable(bars);

        bars->setData(datax, ampl->at(c));
        bars->setBrush(brushes[c]);
        bars->setPen(pens[c]);
        bars->setWidth(width);

        bars->setBarsGroup(barsGroup);
    }

    mPlot->rescaleAxes();
    mPlot->replot();

    return true;
}


