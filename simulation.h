#ifndef SIMULATION_H
#define SIMULATION_H

#include <QObject>
#include <QWidget>
#include <QDateTime>
#include "globals.h"

class QCustomPlot;

class Simulation : public QObject
{
    Q_OBJECT

    int mMachineId, mWorkerId, mTaskId;
    bool log(Event e, int id_extra, QString desc);
    int production(bool isSummary, int circulation, float waste_in, float waste_out, float waste_recycled, float control, float quantity_in, float quantity_out, int ctrlMessage);
    QCustomPlot* mPlot;
public:
    explicit Simulation(QWidget *parentWidget);
    ~Simulation();

    bool run(const int machineId, const QDateTime from = QDateTime::currentDateTime(), const QDateTime to = QDateTime::currentDateTime());

signals:

public slots:
};

#endif // SIMULATION_H
