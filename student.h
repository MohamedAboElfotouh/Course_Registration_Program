#ifndef STUDENT_H
#define STUDENT_H
#include "user.h"
class student : public user
{
public:
    student(QString user, QString id, QString pass, QString first, QString last, QString r , QString major1);
    void setMajor(QString mj);
    void updateCredits(int cr);
    int getCredits() const;
    QString getMajor() const;

private:
    QString major;
    int total_credits;

};

#endif // STUDENT_H
