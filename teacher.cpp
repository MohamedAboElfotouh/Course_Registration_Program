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
