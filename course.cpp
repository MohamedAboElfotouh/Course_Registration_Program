#include "course.h"
course::course(vector<QChar> ds, int sh, int sm, int eh, int em, unsigned int cr_hrs, QString nm, int code, int max_cp, QString dep, teacher* t) : course_schedule(ds, sh, sm, eh, em)
{
    credit_hours = cr_hrs;
    name = nm;
    CRN = code;
    max_capacity = max_cp;
    department = dep;
    teacher_assigned = t;
    cur_capacity = 0;
}

int course::getStartingHour()
{
    return course_schedule.getStartingHour();
}
int course::getStartingMin()
{
    return course_schedule.getStartingMin();
}
int course::getEndingHour()
{
    return course_schedule.geEndingHour();
}
int course::getEndingMin()
{
    return course_schedule.getEndingMin();
}
int course::getCurrentCapacity()
{
    return cur_capacity;
}
int course::getMaxCapacity()
{
    return max_capacity;
}
int course::getCRN()
{
    return CRN;
}
unsigned int course::getCreditHours()
{
    return credit_hours;
}
QString course::getName()
{
    return name;
}
QString course::getDepartment()
{
    return department;
}

vector <student*> course::getStudentsEnrolled()
{
    return students_enrolled;
}
teacher* course::getTeacherAssigned()
{
    return teacher_assigned;
}

void course::addStudent(student* s)
{
    students_enrolled.push_back(s);
}
