#include "schedule.h"

schedule::schedule(QString ds, int sh, int sm, int eh, int em)
{
    days = ds;
    starting_hour = sh;
    starting_min = sm;
    ending_hour = eh;
    ending_min = em;
}

int schedule::getStartingHour()
{
    return starting_hour;
}
int schedule::getStartingMin()
{
    return starting_min;
}
int schedule::getEndingHour()
{
    return ending_hour;
}
int schedule::getEndingMin()
{
    return ending_min;
}

QString schedule::getDays()
{
    return days;
}

void schedule::setStartingHour(int sh)
{
    starting_hour = sh;
}
void schedule::setStartingMin(int sm)
{
    starting_min = sm;
}
void schedule::setEndingHour(int eh)
{
    ending_hour = eh;
}
void schedule::setEndingMin(int em)
{
    ending_min = em;
}

void schedule::setDays(QString ds)
{
    days = ds;
}
