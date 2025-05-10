#include "teacher.h"

teacher::teacher(QString User, QString id, QString pass, QString first, QString last, QString r, QString dep): user(User, id, pass, first, last, r), department(dep) {}

void teacher::setSalary(int s)
{
    salary = s;
}

void teacher::setDepartment(QString dep)
{
    department = dep;
}
int teacher::getSalary() const
{
    return salary;
}
QString teacher::getDepartment() const
{
    return department;
}

void teacher::addCourse(course* c)
{
    courses_taught.push_back(c);
}
void teacher::removeCourse(course *c)
{
    vector<course*>::iterator wanted_it =  find(courses_taught.begin(), courses_taught.end(), c);
    if(wanted_it != courses_taught.end())
    {
        courses_taught.erase(wanted_it);
    }
}

vector<course*> teacher::getCoursesTaught()
{
    return courses_taught;
}
