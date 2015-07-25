#ifndef SIMULATION_H
#define SIMULATION_H

#include <QObject>
#include <QWidget>
#include <QDateTime>
#include "tools/sql.h"
#include "globals.h"

#define min2sec(__minutes__) (__minutes__ * 60)
#define hour2sec(__hour__) (__hour__ * 3600)


class Simulation : public QObject
{
    Q_OBJECT

    int mMachineId, mWorkerId, mTaskId;
    float mRemains;
    QDateTime mDateTime;


    QDateTime incDT(QDateTime &dt, int seconds, float deviationPercents = 0.0f);
    bool incCurrentDT(int seconds, float deviationPercents = 0.0f);
    bool incCurrentDTMinutes(int minutes, float deviationPercents = 0.0f){ return incCurrentDT(min2sec(minutes), deviationPercents); }
    bool incCurrentDTHours(int hours, float deviationPercents = 0.0f){ return incCurrentDT(hour2sec(hours), deviationPercents); }


    SqlResult getRandomRow(const QString tableName, const QString conditions = QString());

    int generateTasks(const int id_machine, const QDateTime dt, const QDateTime dt_exped);

    bool log(Event e, int id_extra = 0, QString desc = QString());
    int production(bool isSummary, int circulation = 1, float waste_in = 0, float waste_out = 0, float waste_recycled = 0, float control = 0, float quantity_in = 0, float quantity_out = 0, int ctrlMessage = 0 );


public:
    explicit Simulation();
    ~Simulation();

    static float getRandomValue( float minValue = 0.0f, int maxValue = 1.0f);
    static int getRandomIndex( int minIndex, int maxIndex);
    static float getValueWithDeviation( float value, float deviationPercents);
    static int getCountWithDeviation( int count, float deviationPercents);
    static bool getRandomEvent(float percentSuccess = 50.0f);


    bool run(const int id_machine, const QDateTime from = QDateTime::currentDateTime(), const QDateTime to = QDateTime::currentDateTime());

signals:

public slots:
};

#endif // SIMULATION_H
