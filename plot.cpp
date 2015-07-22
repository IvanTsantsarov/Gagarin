#include <QVector>

#include "plot.h"
#include "tools/sql.h"
#include "tools/common.h"
#include "tools/commongui.h"


Plot::Plot(QWidget *parentWidget) : mParentWidget(parentWidget)
{
    mPlot = NULL;
    mIsLegend = false;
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

bool Plot::sortVectorList(QList<QVector<double> > &vl, int index, bool isAscending)
{
    int vectorsCount = vl.count();

    if( index >= vectorsCount)
        return false;

    if( vectorsCount < 2)
        return false;

    int doublesCount = vl[0].count();

    if( doublesCount < 2)
        return false;

    foreach( QVector<double> v, vl)
    {
        if( v.count() != doublesCount)
            return false;
    }

    QVector<double> vec = vl[index];

    for( int di = 0; di < doublesCount; di ++)
    {
        bool isSwap = false;

        if( isAscending)
        {
            if( vec[di] < vec[di+1] )
                isSwap = true;
        }else
        {
            if( vec[di] > vec[di+1] )
                isSwap = true;
        }

        if( isSwap)
        {
            foreach( QVector<double> v, vl)
            {
                double swap = v[di];
                v[di] = v[di+1];
                v[di+1] = swap;
            }
        }
    }

    return true;
}

bool Plot::redrawBarsGroups()
{
    QVector<double> datax;
    QList< QVector<double> > amplNorm = normVectorList(mData);

    for( int g = 1; g <= mSeriesCount; g ++)
        datax.append(g);

    QCPBarsGroup *barsGroup = new QCPBarsGroup(mPlot);


    mPlot->xAxis->setTicks(false);
    mPlot->yAxis->setTicks(false);
    mPlot->yAxis->setLabel("Броя");


    for( int c = 0; c < amplNorm.count(); c ++)
    {
        QCPBars *bars = new QCPBars(mPlot->xAxis, mPlot->yAxis);
        mPlot->addPlottable(bars);
        bars->setName(mLegendBars[c]);

        bars->setData(datax, amplNorm[c]);
        bars->setBrush(mBrushes[c]);
        bars->setPen(mPens[c]);
        bars->setWidth(mBarsWidth);

        bars->setBarsGroup(barsGroup);

        const QVector< double > &v = mData[c];
        const QVector< double > &vNorm = amplNorm[c];
        double stepX = mBarsWidth + 0.02;
        double startX = - stepX * mData.count() * 0.5;
        startX += stepX * 0.5;

        for( int l = 0; l < v.count(); l ++)
        {
            QCPItemText* txt = new QCPItemText(mPlot);
            txt->setPositionAlignment(Qt::AlignVCenter | Qt::AlignRight);
            txt->setText(Common::formatInt((int)v[l]));
            txt->setRotation(90);
            double posx = datax[l] + startX + stepX * c;
            txt->position->setCoords(posx, vNorm[l]);
            txt->setColor(mPens[c].color());
        }

    }

    // workers names
    for( int s = 0; s < mSeriesCount; s ++ )
    {
        QCPItemText* txt = new QCPItemText(mPlot);
        txt->setText(mSeriesNames[s]);
        double y = amplNorm[0][s] * 0.5;
        txt->position->setCoords(datax[s], y );
        txt->setPositionAlignment(Qt::AlignBottom | Qt::AlignHCenter);

        QFont fnt = txt->font();
        fnt.setPixelSize(18);
        txt->setFont( fnt );
        txt->setColor(QColor(100, 100, 100, 100));
    }

    // set legend
    mPlot->legend->setVisible(mIsLegend);
    mPlot->legend->setSelectableParts(QCPLegend::spItems);

    mPlot->setInteractions(QCP::iSelectLegend | QCP::iSelectPlottables );

    mPlot->rescaleAxes();
    mPlot->yAxis->setRange(0, 1.2);
    mPlot->replot();



    return true;
}

bool Plot::drawBarsGroups(const QList< QVector<double> >& data, int seriesCount, float width,
                          const QList<QBrush> &brushes, const QList<QPen> &pens,
                          QStringList legendBars, QStringList seriesNames, bool isLegend )
{
    if( mPlot )
        delete mPlot;

    mPlot = new QCustomPlot(mParentWidget);
    mParentWidget->layout()->addWidget(mPlot);

    mData = data;
    mBarsWidth = width;
    mSeriesCount = seriesCount;
    mBrushes = brushes;
    mPens = pens;
    mLegendBars = legendBars;
    mSeriesNames = seriesNames;
    mIsLegend = isLegend;


    if( !redrawBarsGroups() )
        return false;

    connect( mPlot->legend, SIGNAL(selectionChanged(QCPLegend::SelectableParts)) , this, SLOT(onLegendSelectionChanged(QCPLegend::SelectableParts)) );

    return true;
}

void Plot::showLegend(bool isShow)
{
    if( !mPlot || !mPlot->legend)
        return;
    mIsLegend = isShow;
    mPlot->legend->setVisible(isShow);
    mPlot->replot();
}

void Plot::onLegendSelectionChanged(QCPLegend::SelectableParts parts)
{
    QList<QCPAbstractLegendItem *> items = mPlot->legend->selectedItems();
    if( items.count() < 1)
        return;

    QCPAbstractLegendItem * item = items.first();
    int index = -1;
    for( int i = 0; i < mPlot->legend->itemCount(); i ++ )
    {
        if( mPlot->legend->item(i) == item )
        {
            index = i;
            break;
        }
    }

    if( index == -1)
        return;


}


