#ifndef STATISTICS_H
#define STATISTICS_H

#include <QWidget>

class Plot;

class Statistics
{
    Plot* mPlot;
    bool mIsLegend;
public:
    Statistics(QWidget* plotWidget);
    ~Statistics();

    void showPlotLegend(bool isVisible);
    bool plotWorkersProductivityBars(const QList<int> idList, const QDateTime from, const QDateTime to, const QStringList names, bool isLegend);
    bool plotWorkersProductivityTrend(const QList<int> idList, const QDateTime from, const QDateTime to, const QStringList names, bool isLegend);
};

#endif // STATISTICS_H
