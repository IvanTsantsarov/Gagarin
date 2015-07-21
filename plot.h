#ifndef PLOT_H
#define PLOT_H

#include <QStringList>
#include <QBrush>
#include <QPen>

class QCustomPlot;
class SqlResult;

class Plot : public QObject
{
    Q_OBJECT

    QCustomPlot* mPlot;
    QWidget* mParentWidget;

    QVector<double> normVector(const QVector<double> &v);
    QList< QVector<double> > normVectorList(const QList<QVector<double> > &vl);

public:
    explicit Plot(QWidget* parentWidget);
    ~Plot();

    bool drawBarsGroups(const QList<QVector<double> > &ampl,
                        int seriesCount, float width,
                        const QList<QBrush>& brushes, const QList<QPen>& pens,
                        QStringList legendBars = QStringList(), QStringList seriesNames = QStringList(), bool isLegend = false);

    void showLegend(bool isShow = true);

signals:

public slots:
};

#endif // PLOT_H
