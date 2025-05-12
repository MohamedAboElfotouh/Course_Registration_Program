#ifndef SCHEDULE_H
#define SCHEDULE_H
#include <QString>
using namespace std;
class schedule
{
public:
    schedule(QString ds, int sh, int sm, int eh, int em);
    int getStartingHour();
    int getStartingMin();
    int getEndingHour();
    int getEndingMin();
    QString getDays();
    void setStartingHour(int sh);
    void setStartingMin(int sm);
    void setEndingHour(int eh);
    void setEndingMin(int em);
    void setDays(QString ds);

private:
    QString days;
    int starting_hour, starting_min, ending_hour, ending_min;

};

#endif // SCHEDULE_H
