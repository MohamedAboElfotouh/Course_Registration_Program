#include "student.h"

student::student(QString User, QString id, QString pass, QString first, QString last, QString r , QString major1): user(User, id, pass, first, last, r) , major(major1){}

void student::setMajor(QString mj)
{
    major = mj;
}
void student::updateCredits(int cr)
{
    total_credits = cr;
}
int student::getCredits() const
{
    return total_credits;
}
QString student::getMajor() const
{
    return major;
}

void student::register_course(course* c)
{
    courses_enrolled.push_back(c);
}
vector <course*> student::getCoursesEnrolled()
{
    return courses_enrolled;
}
void student::drop_course(course* c)
{
    vector<course*>::iterator wanted_it =  find(courses_enrolled.begin(), courses_enrolled.end(), c);
    if(wanted_it != courses_enrolled.end())
    {
        courses_enrolled.erase(wanted_it);
    }
}
void student::print_report()
{
    return;
}
