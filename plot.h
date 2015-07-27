#ifndef PLOT_H
#define PLOT_H

#include <QStringList>
#include <QBrush>
#include <QPen>

#include "tools/qcustomplot.h"

class SqlResult;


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
    double mBarsWidth;
    int mSeriesCount;
    QList<QBrush> mBrushes;
    QList<QPen> mPens;
    QStringList mLegendBars;
    QStringList mSeriesNames;
    bool mIsLegend;

    void addScroll(int sz);

    bool redrawBarsGroups();
    bool redrawTrends();

public:
    explicit Plot(QWidget* parentWidget);
    ~Plot();

    static bool sortVectorList(QList<QVector<double> > &vl, int index = 0, bool isAscending = false);

    bool drawBarsGroups(const QList<QVector<double> > &data,
                        int seriesCount, float width,
                        const QList<QBrush>& brushes, const QList<QPen>& pens,
                        QStringList legendBars = QStringList(), QStringList seriesNames = QStringList(), bool isLegend = false);

    bool drawTrends(const QList<QVector<double> > &data,
                        const QList<QPen>& pens,
                        QStringList legendBars = QStringList(), bool isLegend = false);

    void showLegend(bool isShow = true);

signals:

private slots:

    void onLegendSelectionChanged(QCPLegend::SelectableParts parts);

    void horzScrollBarChanged(int value);
    void xAxisChanged(QCPRange range);
};

#endif // PLOT_H
