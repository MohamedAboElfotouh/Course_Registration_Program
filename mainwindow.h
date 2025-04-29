#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "student.h"
#include "teacher.h"
#include "user.h"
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
    void addStudent(const student& s);
    void addTeacher(const teacher& t);
    student* findStudent(const QString& username);
    teacher* findTeacher(const QString& username);
    int nxt_id = 2;
    const user admin;
    vector <student> registeredStudents;
    vector <teacher> registeredTeachers;

private slots:
    void on_loginPushButton_clicked();

    void on_registerPushButton_clicked();

private:
    Ui::MainWindow *ui;

};
#endif // MAINWINDOW_H
