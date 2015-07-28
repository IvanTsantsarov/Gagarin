#include <QVector>

#include "plot.h"
#include "tools/sql.h"
#include "tools/common.h"
#include "tools/commongui.h"


Plot::Plot(QWidget *parentWidget) : mParentWidget(parentWidget)
{
    mPlot = NULL;
    mScrollHor = NULL;
    mIsLegend = false;
}

Plot::~Plot()
{
    if( mPlot )
        delete mPlot;
}

void Plot::addScroll(int sz)
{
    if( mScrollHor )
        delete mScrollHor;

    mScrollHor = new QScrollBar(Qt::Horizontal, mParentWidget);
    mScrollHorSz = sz;
    mParentWidget->layout()->addWidget(mScrollHor);

    mScrollHor->setRange(1, mScrollHorSz * 100);

    connect(mScrollHor, SIGNAL(valueChanged(int)), this, SLOT(horzScrollBarChanged(int)));
    connect(mPlot->xAxis, SIGNAL(rangeChanged(QCPRange)), this, SLOT(xAxisChanged(QCPRange)));
}


void Plot::horzScrollBarChanged(int value)
{
    if( qAbs(mPlot->xAxis->range().lower - (double)value*0.01) >  0.01 )
    {
        double rangeSz = mPlot->xAxis->range().size();
        double minVal = (double)value * 0.01;
        mPlot->xAxis->setRange(minVal, minVal + rangeSz);
        mPlot->replot();
    }
}

void Plot::xAxisChanged(QCPRange range)
{
    /*
    mScrollHor->setValue(qRound(range.center()*100.0)); // adjust position of scroll bar slider
    mScrollHor->setPageStep(qRound(range.size()*100.0)); // adjust size of scroll bar slider
    */
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Vectors
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////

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

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Bars
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////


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

    mPlot->yAxis->setUpperEnding(QCPLineEnding::esSpikeArrow);
    mPlot->xAxis->setUpperEnding(QCPLineEnding::esSquare);

    mPlot->xAxis->grid()->setVisible(false);
    mPlot->xAxis->grid()->setSubGridVisible(false);
    mPlot->yAxis->grid()->setVisible(false);
    mPlot->yAxis->grid()->setSubGridVisible(false);

    //mPlot->rescaleAxes();
    mPlot->yAxis->setRange(0, 1.2);
    mPlot->replot();

    QCPRange range = mPlot->xAxis->range();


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

    addScroll(seriesCount);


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

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Trends
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool Plot::redrawTrends()
{
    QVector<double> datax;
    int countX = mData[0].length();
    datax.reserve(countX);

    for( int xi = 0; xi < countX; xi ++ )
        datax.append(xi);

    mPlot->addLayer("abovemain", mPlot->layer("main"), QCustomPlot::limAbove);
    mPlot->addLayer("belowmain", mPlot->layer("main"), QCustomPlot::limBelow);


    for( int ti = 0; ti = mData.length(); ti ++ )
    {
        // create and configure plottables:
        QCPGraph *graph = mPlot->addGraph();
        if( datax.count() != mData[ti].count())
        {
            Common::printError( QString("PLot::redrawTrends(): Serie %1 differs in count from others (%2 != %3)!").arg(ti).arg(datax.count()).arg(mData[ti].count()) );
            return false;
        }

        graph->setData(datax, mData[ti]);
        graph->setScatterStyle(QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::black, 1.5), QBrush(Qt::white), 9));
        if( mPens.length() )
            graph->setPen(mPens[ti]);

        graph->setLayer("abovemain");
    }

    // move bars above graphs and grid below bars:
    mPlot->addLayer("abovemain", mPlot->layer("main"), QCustomPlot::limAbove);
    mPlot->addLayer("belowmain", mPlot->layer("main"), QCustomPlot::limBelow);
    graph1->setLayer("abovemain");
    mPlot->xAxis->grid()->setLayer("belowmain");
    mPlot->yAxis->grid()->setLayer("belowmain");

    // set some pens, brushes and backgrounds:
    mPlot->xAxis->setBasePen(QPen(Qt::white, 1));
    mPlot->yAxis->setBasePen(QPen(Qt::white, 1));
    mPlot->xAxis->setTickPen(QPen(Qt::white, 1));
    mPlot->yAxis->setTickPen(QPen(Qt::white, 1));
    mPlot->xAxis->setSubTickPen(QPen(Qt::white, 1));
    mPlot->yAxis->setSubTickPen(QPen(Qt::white, 1));
    mPlot->xAxis->setTickLabelColor(Qt::white);
    mPlot->yAxis->setTickLabelColor(Qt::white);
    mPlot->xAxis->grid()->setPen(QPen(QColor(140, 140, 140), 1, Qt::DotLine));
    mPlot->yAxis->grid()->setPen(QPen(QColor(140, 140, 140), 1, Qt::DotLine));
    mPlot->xAxis->grid()->setSubGridPen(QPen(QColor(80, 80, 80), 1, Qt::DotLine));
    mPlot->yAxis->grid()->setSubGridPen(QPen(QColor(80, 80, 80), 1, Qt::DotLine));
    mPlot->xAxis->grid()->setSubGridVisible(true);
    mPlot->yAxis->grid()->setSubGridVisible(true);
    mPlot->xAxis->grid()->setZeroLinePen(Qt::NoPen);
    mPlot->yAxis->grid()->setZeroLinePen(Qt::NoPen);
    mPlot->xAxis->setUpperEnding(QCPLineEnding::esSpikeArrow);
    mPlot->yAxis->setUpperEnding(QCPLineEnding::esSpikeArrow);
    QLinearGradient plotGradient;
    plotGradient.setStart(0, 0);
    plotGradient.setFinalStop(0, 350);
    plotGradient.setColorAt(0, QColor(80, 80, 80));
    plotGradient.setColorAt(1, QColor(50, 50, 50));
    mPlot->setBackground(plotGradient);
    QLinearGradient axisRectGradient;
    axisRectGradient.setStart(0, 0);
    axisRectGradient.setFinalStop(0, 350);
    axisRectGradient.setColorAt(0, QColor(80, 80, 80));
    axisRectGradient.setColorAt(1, QColor(30, 30, 30));
    mPlot->axisRect()->setBackground(axisRectGradient);

    mPlot->rescaleAxes();
    mPlot->yAxis->setRange(0, 2);
}

bool Plot::drawBarsGroups(const QList< QVector<double> >& data, int seriesCount, float width,
                          const QList<QBrush> &brushes, const QList<QPen> &pens,
                          QStringList legendBars, QStringList seriesNames, bool isLegend )
{
    if( mPlot )
        delete mPlot;

    mPlot = new QCustomPlot(mParentWidget);
    mParentWidget->layout()->addWidget(mPlot);

    addScroll(seriesCount);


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

bool Plot::drawTrends(const QList<QVector<double> > &data, const QList<QPen> &pens, QStringList legendBars, bool isLegend)
{
    if( mPlot )
        delete mPlot;

    mPlot = new QCustomPlot(mParentWidget);
    mParentWidget->layout()->addWidget(mPlot);

    mData = data;
    mPens = pens;
    mLegendBars = legendBars;
    mIsLegend = isLegend;

    if( !redrawTrends() )
        return false;

    return true;

}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Legend
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////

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

void Plot::addScroll(int sz)
{
    if( mScrollHor )
        delete mScrollHor;

    mScrollHor = new QScrollBar(Qt::Horizontal, mParentWidget);
    mScrollHorSz = sz;
    mParentWidget->layout()->addWidget(mScrollHor);

    mScrollHor->setRange(1, mScrollHorSz * 100);

    connect(mScrollHor, SIGNAL(valueChanged(int)), this, SLOT(horzScrollBarChanged(int)));
//    connect(mPlot->xAxis, SIGNAL(rangeChanged(QCPRange)), this, SLOT(xAxisChanged(QCPRange)));
}


void Plot::horzScrollBarChanged(int value)
{
    if( qAbs(mPlot->xAxis->range().lower - (double)value*0.01) >  0.01 )
    {
        double rangeSz = mPlot->xAxis->range().size();
        double minVal = (double)value * 0.01;
        mPlot->xAxis->setRange(minVal, minVal + rangeSz);
        mPlot->replot();
    }
}

/*
void Plot::xAxisChanged(QCPRange range)
{

    mScrollHor->setValue(qRound(range.center()*100.0)); // adjust position of scroll bar slider
    mScrollHor->setPageStep(qRound(range.size()*100.0)); // adjust size of scroll bar slider
}
    */

