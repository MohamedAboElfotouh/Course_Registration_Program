#ifndef COURSE_H
#define COURSE_H
#include "schedule.h"
#include <QString>
#include <vector>
using namespace std;

class student;
class teacher;
class course
{
public:
    course(vector<QChar> ds, int sh, int sm, int eh, int em, unsigned int cr_hrs, QString nm, int code, int max_cp, QString dep, teacher* t);
    int getStartingHour();
    int getStartingMin();
    int getEndingHour();
    int getEndingMin();
    unsigned int getCreditHours();
    QString getName();
    QString getDepartment();
    int getCurrentCapacity();
    int getMaxCapacity();
    int getCRN();
    vector <student*> getStudentsEnrolled();
    teacher* getTeacherAssigned();
    void addStudent(student* s);



private:
    schedule course_schedule;
    unsigned int credit_hours;
    QString name, department;
    int cur_capacity, max_capacity, CRN;
    vector <student*> students_enrolled;
    teacher* teacher_assigned;
};

#endif // COURSE_H
