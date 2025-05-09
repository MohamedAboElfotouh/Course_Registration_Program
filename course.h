#ifndef COURSE_H
#define COURSE_H
#include "schedule.h"
#include "student.h"
#include "teacher.h"
#include <string>
#include <vector>
using namespace std;
class course
{
public:
    course(vector<char> ds, int sh, int sm, int eh, int em, unsigned int cr_hrs, string nm, int code, int max_cp, string dep, teacher* t);
    int getStartingHour();
    int getStartingMin();
    int geEndingHour();
    int getEndingMin();
    unsigned int getCreditHours();
    string getName();
    string getDepartment();
    int getCurrentCapacity();
    int getMaxCapacity();
    int getCRN();
    vector <student*> getStudentsEnrolled();
    teacher* getTeacherAssigned();
    void addStudent(student* s);



private:
    schedule course_schedule;
    unsigned int credit_hours;
    string name, department;
    int cur_capacity, max_capacity, CRN;
    vector <student*> students_enrolled;
    teacher* teacher_assigned;
};

#endif // COURSE_H
