#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "user.h"
#include "course.h"
#include <QList>
#include <map>
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void addUser(user* u);
    void deleteUser(user* u);
    user* findUser(const QString& username);
    int nxt_id = 2;
    user admin;
    int getUserNum();
    int getCoursesNum();
    user* getUser(int idx);
    course* getCourse(int idx);
    void saveUsersToFile();
    void loadUsersFromFile();
    void saveCoursesToFile();
    void loadCoursesFromFile();
    void removeCourse(course* c);
    vector <student*> getStudents();
    vector <teacher*> getTeachers();
    void addCourse(course* c);
    course* findCourse(const int& CRN);
    vector <course*> coursesAvailable;
    bool checkWaitlist(course* c);
    void addToWaitList(course* c, student* s);
    bool isInWaitList(course* c, student* s);
    void removeFromWaitList(student * s);


private slots:
    void on_loginPushButton_clicked();

private:
    Ui::MainWindow *ui;
    vector <user*> registeredUsers;
    map<course*,QList<student*>> waitList;
};
#endif // MAINWINDOW_H
