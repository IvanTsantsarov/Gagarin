#ifndef SIMULATION_H
#define SIMULATION_H

#include <QObject>
#include <QWidget>
#include <QDateTime>
#include "tools/sql.h"
#include "globals.h"

#define min2sec(__minutes__) (__minutes__ * 60)
#define hour2sec(__hour__) (__hour__ * 3600)


class QCustomPlot;

class Simulation : public QObject
{
    Q_OBJECT

    int mMachineId, mWorkerId, mTaskId;
    float mRemains;
    QDateTime mDateTime;
    QCustomPlot* mPlot;

    float getRandomValue( float minValue, int maxValue);
    int getRandomIndex( int minIndex, int maxIndex);
    float getValueWithDeviation( float value, float deviationPercents);
    int getCountWithDeviation( int count, float deviationPercents);
    bool getRandomEvent(float percentSuccess = 50.0f);

    QDateTime incDT(QDateTime &dt, int seconds, float deviationPercents = 0.0f);
    bool incCurrentDT(int seconds, float deviationPercents = 0.0f);
    bool incCurrentDTMinutes(int minutes, float deviationPercents = 0.0f){ return incCurrentDT(min2sec(minutes), deviationPercents); }
    bool incCurrentDTHours(int hours, float deviationPercents = 0.0f){ return incCurrentDT(hour2sec(hours), deviationPercents); }


    SqlResult getRandomRow(const QString tableName, const QString conditions = QString());

    int generateTasks(const int id_machine, const QDateTime dt, const QDateTime dt_exped);

    bool log(Event e, int id_extra = 0, QString desc = QString());
    int production(bool isSummary, int circulation, float waste_in, float waste_out, float waste_recycled, float control, float quantity_in, float quantity_out, int ctrlMessage);


public:
    explicit Simulation(QWidget *parentWidget);
    ~Simulation();

    bool run(const int id_machine, const QDateTime from = QDateTime::currentDateTime(), const QDateTime to = QDateTime::currentDateTime());

signals:

public slots:
};

#endif // SIMULATION_H
