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
