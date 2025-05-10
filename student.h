#ifndef STUDENT_H
#define STUDENT_H
#include "user.h"
#include "course.h"
#include <vector>
using namespace std;
class student : public user
{
public:
    student(QString user, QString id, QString pass, QString first, QString last, QString r , QString major1);
    void setMajor(QString mj);
    void updateCredits(int cr);
    int getCredits() const;
    QString getMajor() const;
    void register_course(course* c);
    vector <course*> getCoursesEnrolled();
    void drop_course(course* c);
    void print_report();

private:
    QString major;
    int total_credits;
    vector <course*> courses_enrolled;
};

#endif // STUDENT_H
