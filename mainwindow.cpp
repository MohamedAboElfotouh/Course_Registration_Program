#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "login.h"
#include "registerWindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_loginPushButton_clicked()
{
    hide();
    login* Login = new login(this);
    Login->show();
}


void MainWindow::on_registerPushButton_clicked()
{
    hide();
    registerWindow* Register = new registerWindow(this);
    Register->show();
}

void MainWindow::addStudent(const student& s)
{
    registeredStudents.push_back(s);
}

void MainWindow::addTeacher(const teacher& t)
{
    registeredTeachers.push_back(t);
}

student* MainWindow::findStudent(const QString& username) {
    auto it = find_if(registeredStudents.begin(), registeredStudents.end(),
                           [&username](const student& Student) {
                               return Student.getUsername() == username;
                           });
    if (it != registeredStudents.end()) {
        return &(*it);
    } else {
        return nullptr;
    }
}

teacher* MainWindow::findTeacher(const QString& username) {
    auto it = find_if(registeredTeachers.begin(), registeredTeachers.end(),
                           [&username](const teacher& Teacher) {
                               return Teacher.getUsername() == username;
                           });
    if (it != registeredTeachers.end()) {
        return &(*it);
    } else {
        return nullptr;
    }
}

