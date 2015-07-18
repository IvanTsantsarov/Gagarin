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
public:
    explicit Plot(QWidget* parentWidget);
    ~Plot();

    bool drawBarsGroups(QList<QVector<double> > *ampl,
                        int seriesCount, float width,
                        const QList<QBrush>& brushes, const QList<QPen>& pens,
                        QStringList legendBars = QStringList(), QStringList seriesNames = QStringList());

signals:

public slots:
};

#endif // PLOT_H
