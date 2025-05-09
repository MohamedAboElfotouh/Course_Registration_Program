#ifndef SCHEDULE_H
#define SCHEDULE_H
#include <vector>
using namespace std;
class schedule
{
public:
    schedule(vector <char> ds, int sh, int sm, int eh, int em);
    int getStartingHour();
    int getStartingMin();
    int geEndingHour();
    int getEndingMin();
    void setStartingHour(int sh);
    void setStartingMin(int sm);
    void setndingHour(int eh);
    void setEndingMin(int em);
    void setDays(vector <char> ds);

private:
    vector <char> days;
    int starting_hour, starting_min, ending_hour, ending_min;

};

#endif // SCHEDULE_H
