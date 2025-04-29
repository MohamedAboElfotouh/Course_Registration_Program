#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "login.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , admin("admin", "1", "12345", "Mohamed", "AboElfotouh"), ui(new Ui::MainWindow)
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

void MainWindow::addStudent(const student& Student) {
    registeredStudents.push_back(Student);
}

void MainWindow::addTeacher(const teacher& Teacher) {
    registeredTeachers.push_back(Teacher);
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

