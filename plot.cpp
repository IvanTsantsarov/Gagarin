#include <QVector>

#include "plot.h"
#include "tools/sql.h"
#include "tools/qcustomplot.h"
#include "tools/common.h"
#include "tools/commongui.h"


Plot::Plot(QWidget *parentWidget) : mParentWidget(parentWidget)
{
    mPlot = NULL;
}

Plot::~Plot()
{
    if( mPlot )
        delete mPlot;
}

QVector<double> Plot::normVector(const QVector<double>& v)
{
    double vmax = 0.0;
    foreach( double val, v)
    {
        if( vmax < val)
            vmax = val;
    }

    double k = vmax > 0.000001 ? (1.0 / vmax) : 0.0;
    QVector<double> r;

    r.reserve(v.count());

    foreach( double val, v)
    {
        r.append(val * k);
    }

    return r;
}

QList<QVector<double> > Plot::normVectorList(const QList<QVector<double> >& vl)
{
    QList<QVector<double> > r;
    r.reserve(vl.count());

    foreach( QVector<double> v, vl)
        r.append(normVector(v));

    return r;
}


bool Plot::drawBarsGroups(const QList< QVector<double> >& ampl, int seriesCount, float width,
                          const QList<QBrush> &brushes, const QList<QPen> &pens,
                          QStringList legendBars, QStringList seriesNames, bool isLegend )
{
    if( mPlot )
        delete mPlot;

    mPlot = new QCustomPlot(mParentWidget);
    mParentWidget->layout()->addWidget(mPlot);

    QVector<double> datax;
    QList< QVector<double> > amplNorm = normVectorList(ampl);

    for( int g = 1; g <= seriesCount; g ++)
        datax.append(g);

    QCPBarsGroup *barsGroup = new QCPBarsGroup(mPlot);


    mPlot->xAxis->setTicks(false);
    mPlot->yAxis->setTicks(false);
    mPlot->yAxis->setLabel("Броя");



    for( int c = 0; c < amplNorm.count(); c ++)
    {
        QCPBars *bars = new QCPBars(mPlot->xAxis, mPlot->yAxis);
        mPlot->addPlottable(bars);
        bars->setName(legendBars[c]);

        bars->setData(datax, amplNorm[c]);
        bars->setBrush(brushes[c]);
        bars->setPen(pens[c]);
        bars->setWidth(width);

        bars->setBarsGroup(barsGroup);

        const QVector< double > &v = ampl[c];
        const QVector< double > &vNorm = amplNorm[c];
        double stepX = width + 0.02;
        double startX = - stepX * ampl.count() * 0.5;
        startX += stepX * 0.5;

        for( int l = 0; l < v.count(); l ++)
        {
            QCPItemText* txt = new QCPItemText(mPlot);
            txt->setPositionAlignment(Qt::AlignVCenter | Qt::AlignRight);
            txt->setText(Common::formatInt((int)v[l]));
            txt->setRotation(90);
            double posx = datax[l] + startX + stepX * c;
            txt->position->setCoords(posx, vNorm[l]);
            txt->setColor(pens[c].color());
        }

    }

    for( int s = 0; s < seriesCount; s ++ )
    {
        QCPItemText* txt = new QCPItemText(mPlot);
        txt->setText(seriesNames[s]);
        txt->setPositionAlignment(Qt::AlignTop | Qt::AlignHCenter);
        txt->position->setCoords(datax[s], amplNorm[0][s] * 0.5 );
        QFont fnt = txt->font();
        fnt.setPixelSize(18);
        txt->setFont( fnt );
        txt->setColor(QColor(100, 100, 100, 100));
    }

    // set legend
    mPlot->legend->setVisible(isLegend);

    // mPlot->setInteractions(QCP::iSelectLegend | QCP::iSelectPlottables | QCP::iSelectItems);

    mPlot->rescaleAxes();
    mPlot->yAxis->setRange(0, 1.2);
    mPlot->replot();

    return true;
}

void Plot::showLegend(bool isShow)
{
    if( !mPlot || !mPlot->legend)
        return;
    mPlot->legend->setVisible(isShow);
    mPlot->replot();
}


