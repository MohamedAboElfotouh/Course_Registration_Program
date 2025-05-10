#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "login.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QPixmap>
#include <QPalette>
#include "student.h"
#include "teacher.h"
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , admin("admin", "1", "12345", "Mohamed", "AboElfotouh", "Admin"), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    nxt_id = 1;
    loadUsersFromFile();
    QPixmap backgroundImage(":/Images/Background_image.jpg");
    QPalette palette;
    palette.setBrush(QPalette::Window, QBrush(backgroundImage));
    this->setAutoFillBackground(true);
    this->setPalette(palette);

}

MainWindow::~MainWindow()
{
    for (user* u : registeredUsers) {
        delete u;
    }

    delete ui;
}

user* MainWindow::getUser(int idx)
{
    return registeredUsers[idx];
}

course* MainWindow::getCourse(int idx)
{
    return coursesAvailable[idx];
}

void MainWindow::on_loginPushButton_clicked()
{
    hide();
    login* Login = new login(this, this);
    Login->show();
}

int MainWindow::getUserNum()
{
    return registeredUsers.size();
}

int MainWindow::getCoursesNum()
{
    return coursesAvailable.size();
}

void MainWindow::addUser(user* u) {
    registeredUsers.push_back(u);

}
void MainWindow::addCourse(course* c)
{
    coursesAvailable.push_back(c);
}

user* MainWindow::findUser(const QString& username)
{
    QString lowerUsername = username.toLower();
    for (user* u : registeredUsers)
    {
        if (u && u->getUsername().toLower() == lowerUsername)
        {
            return u;
        }
    }
    return nullptr;
}

course* MainWindow::findCourse(const int& CRN)
{
    for(course* c: coursesAvailable)
    {
        if(c && c->getCRN() == CRN)
        {
            return c;
        }
    }
    return nullptr;
}

void MainWindow::loadUsersFromFile()
{
    QFile file("./users.txt");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;
        QStringList parts = line.split(",");
        if (parts.size() != 7) continue;
        QString username = parts[0];
        QString firstName = parts[1];
        QString lastName = parts[2];
        QString id = parts[3];
        QString password = parts[4];
        QString role = parts[5];
        QString DeptOrMajor = parts[6];

        user* u = nullptr;
        if (role == "Teacher" ) {
            u = new teacher(username, id, password, firstName, lastName, role, DeptOrMajor);
        } else {
            u = new student(username, id, password, firstName, lastName, role , DeptOrMajor);
        }
        registeredUsers.push_back(u);


    }
    file.close();
}

void MainWindow::saveUsersToFile()
{
    QFile file("./users.txt");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
 QMessageBox::warning(this, "Error", "Cannot save users file.");
        return;
    }
    QTextStream out(&file);
    for (user* u : registeredUsers) {

        out << u->getUsername() << ","<< u->getFirstName() << ","<< u->getLastName() << ","<< u->getID() << ","<< u->getPassword() << ","
            << u->getRole() << ",";
        if (u->getRole() == "Teacher") {
            teacher* t = dynamic_cast<teacher*>(u);
            out << t->getDepartment();
        } else {
         student* s = dynamic_cast<student*>(u);
            out<< s->getMajor();
        }
        out << "\n";
    }
    file.close();
}

vector <student*> MainWindow::getStudents()
{
    vector <student*> students_vec;
    for(user* u: registeredUsers)
    {
        if(u->getRole() == "Student")
        {
            student* s = dynamic_cast<student*>(u);
            students_vec.push_back(s);
        }
    }
    return students_vec;
}

vector <teacher*> MainWindow::getTeachers()
{
    vector <teacher*> teachers_vec;
    for(user* u: registeredUsers)
    {
        if(u->getRole() == "Teacher")
        {
            teacher* t = dynamic_cast<teacher*>(u);
            teachers_vec.push_back(t);
        }
    }
    return teachers_vec;
}



