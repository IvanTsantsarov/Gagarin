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

bool Plot::drawBarsGroups(QList< QVector<double> >* ampl, int seriesCount, float width,
                          const QList<QBrush> &brushes, const QList<QPen> &pens,
                          QStringList legendBars, QStringList seriesNames )
{
    if( mPlot )
        delete mPlot;

    mPlot = new QCustomPlot(mParentWidget);
    mParentWidget->layout()->addWidget(mPlot);

    QVector<double> datax;

    int groupsCount = ampl->length();
    for( int g = 1; g <= seriesCount; g ++)
        datax.append(g);

    QCPBarsGroup *barsGroup = new QCPBarsGroup(mPlot);


    mPlot->xAxis->setTicks(false);
    mPlot->yAxis->setLabel("Броя");

    for( int c = 0; c < ampl->count(); c ++)
    {
        QCPBars *bars = new QCPBars(mPlot->xAxis, mPlot->yAxis);
        mPlot->addPlottable(bars);
        bars->setName(legendBars[c]);

        bars->setData(datax, ampl->at(c));
        bars->setBrush(brushes[c]);
        bars->setPen(pens[c]);
        bars->setWidth(width);

        bars->setBarsGroup(barsGroup);
    }

    for( int s = 0; s < seriesCount; s ++ )
    {
        QCPItemText* txt = new QCPItemText(mPlot);
        txt->setText(seriesNames[s]);
        // txt->setRotation(45.0);
        txt->position->setCoords(datax[s], ampl->at(0)[s] * 0.5);
        // txt->setPen();
        QFont fnt = txt->font();
        fnt.setPixelSize(18);
        txt->setFont( fnt );
        txt->setColor(QColor(100, 100, 100, 100));
    }


    // set legend
    mPlot->legend->setVisible(true);

    // mPlot->setInteractions(QCP::iSelectLegend | QCP::iSelectPlottables | QCP::iSelectItems);

    mPlot->rescaleAxes();
    mPlot->replot();

    return true;
}


