#ifndef TEACHER_H
#define TEACHER_H
#include "user.h"
#include "course.h"
class teacher : public user
{
public:
    teacher(QString User, QString id, QString pass, QString first, QString last, QString r, QString dep);
    void setSalary(int s);
    void setDepartment(QString dep);
    int getSalary() const;
    QString getDepartment() const;
    void addCourse(course* c);
    void removeCourse(course *c);
    vector<course*> getCoursesTaught();

private:
    int salary;
    QString department;
    vector <course*> courses_taught;
};

#endif // TEACHER_H
