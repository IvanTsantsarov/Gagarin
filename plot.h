#ifndef PLOT_H
#define PLOT_H

#include <QStringList>
#include <QBrush>
#include <QPen>

#include "tools/qcustomplot.h"

class SqlResult;



struct PlotVectorDT
{
    QList< QVector<double> > v;
    QVector<QDateTime> dt;
};

class Plot : public QObject
{
    Q_OBJECT

    QCustomPlot* mPlot;
    QWidget* mParentWidget;
    QScrollBar* mScrollHor;
    int mScrollHorSz;

    QVector<double> normVector(const QVector<double> &v);
    QList< QVector<double> > normVectorList(const QList<QVector<double> > &vl);

    QList< QVector<double> > mData;
    PlotVectorDT mDataDT;

    double mBarsWidth;
    int mSeriesCount;
    QList<QBrush> mBrushes;
    QList<QPen> mPens;
    QStringList mLegendNames;
    QStringList mSeriesNames;
    bool mIsLegend;

    void addScroll(int sz);

    bool redrawBarsGroups();
    bool redrawTrendsDT();

public:
    explicit Plot(QWidget* parentWidget);
    ~Plot();

    static bool sortVectorList(QList<QVector<double> > &vl, int index = 0, bool isAscending = false);

    void clearPlot();

    bool drawBarsGroups(const QList<QVector<double> > &data,
                        int seriesCount, float width,
                        const QList<QBrush>& brushes, const QList<QPen>& pens,
                        QStringList legendNames = QStringList(), QStringList seriesNames = QStringList(), bool isLegend = false);

    bool drawTrendsDT(const PlotVectorDT &data,
                        const QList<QPen>& pens,
                        QStringList legendNames = QStringList(), bool isLegend = false);

    void showLegend(bool isShow = true);

signals:

private slots:

    void onLegendSelectionChanged(QCPLegend::SelectableParts parts);

    void horzScrollBarChanged(int value);
    void xAxisChanged(QCPRange range);
};

#endif // PLOT_H
