#include "schedule.h"

schedule::schedule(vector <char> ds, int sh, int sm, int eh, int em)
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
int schedule::geEndingHour()
{
    return ending_hour;
}
int schedule::getEndingMin()
{
    return ending_min;
}
