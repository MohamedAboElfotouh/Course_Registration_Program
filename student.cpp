#include "student.h"

student::student(QString User, QString id, QString pass, QString first, QString last, QString r): user(User, id, pass, first, last, r) {}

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
