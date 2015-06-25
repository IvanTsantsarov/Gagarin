#include "timespan.h"


#define HOURS_PER_DAY  24
#define MINUTES_PER_HOUR  60
#define SECONDS_PER_MINUTE  60
#define MSECONDS_PER_SECONDS  1000


#define MSECONDS_PER_MINUTE (SECONDS_PER_MINUTE * MSECONDS_PER_SECONDS)
#define MSECONDS_PER_HOUR  (MINUTES_PER_HOUR * MSECONDS_PER_MINUTE)
#define MSECONDS_PER_DAY  (HOURS_PER_DAY * MSECONDS_PER_HOUR)



TimeSpan::TimeSpan()
{
    mDays = mHours = mMinutes = mSeconds = mMSeconds = 0;
    mIsValid = true;
}



void TimeSpan::recalc()
{
    if( !mDT1.isValid() || !mDT2.isValid())
    {
        mIsValid = false;
        return;
    }

    quint64 msec = mDT1.msecsTo(mDT2);

    mDays = msec / MSECONDS_PER_DAY;
    quint64 msecDay = mDays * MSECONDS_PER_DAY;

    mHours = (msec - msecDay) / MSECONDS_PER_HOUR;
    quint64 msecHour = mHours * MSECONDS_PER_HOUR;

    mMinutes = (msec - msecDay - msecHour) / MSECONDS_PER_MINUTE;
    quint64 msecMinutes = mMinutes * MSECONDS_PER_MINUTE;

    mSeconds = (msec - msecDay - msecHour - msecMinutes) / MSECONDS_PER_SECONDS;
    quint64 msecSec = mSeconds * MSECONDS_PER_SECONDS;

    mMSeconds = msec - msecDay - msecHour - msecMinutes - msecSec;

    mTimeSpan = msec;
}

TimeSpan::TimeSpan(const QDateTime& dt1, const QDateTime& dt2)
{
    if( dt1 > dt2)
    {
        mDT1 = dt2;
        mDT2 = dt1;
    }else
    {
        mDT1 = dt1;
        mDT2 = dt2;
    }

    recalc();
}

QDateTime TimeSpan::add(const QDateTime &dt)
{
    QDateTime newDT = dt;
    return newDT.addMSecs(mTimeSpan);
}

QDateTime TimeSpan::sub(const QDateTime &dt)
{
    // not implemented
    return QDateTime();
}

