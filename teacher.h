#ifndef TEACHER_H
#define TEACHER_H
#include "user.h"
class teacher : public user
{
public:
    teacher(QString User, QString id, QString pass, QString first, QString last, QString r, QString dep);
    void setSalary(int s);
    void setDepartment(QString dep);
    int getSalary() const;
    QString getDepartment() const;

private:
    int salary;
    QString department;
};

#endif // TEACHER_H
