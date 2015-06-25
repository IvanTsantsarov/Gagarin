#ifndef TIMESPAN_H
#define TIMESPAN_H

#include <QDateTime>

class TimeSpan
{
    QDateTime mDT1, mDT2;
    quint64 mTimeSpan;

    quint64 mDays, mHours, mMinutes, mSeconds, mMSeconds;
    bool mIsValid;

    void recalc();

public:
    TimeSpan();
    TimeSpan(const QDateTime &dt1, const QDateTime &dt2);
    inline bool isValid(){ return mIsValid; }

    inline int days(){ return (int)mDays; }
    inline int hours(){ return (int)mHours; }
    inline int minutes(){ return (int)mMinutes; }
    inline int seconds(){ return (int)mSeconds; }
    inline int mseconds(){ return (int)mMSeconds; }

    QDateTime add(const QDateTime& dt);
    QDateTime sub(const QDateTime& dt);

};

#endif // TIMESPAN_H
