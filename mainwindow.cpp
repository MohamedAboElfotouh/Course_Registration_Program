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
    nxt_id = 2;
    loadUsersFromFile();
    loadCoursesFromFile();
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

void MainWindow::loadCoursesFromFile()
{
    QFile file("./courses.txt");
    if(!file.open(QFile::ReadOnly | QIODevice::Text))
    {
        return;
    }
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;
        if(line.contains(';'))
        {
            QStringList bound = line.split(";");
            QString line2 = bound[0];
            QStringList parts = line2.split(",");
            QString ds = parts[0];
            int sh = parts[1].toInt();
            int sm = parts[2].toInt();
            int eh = parts[3].toInt();
            int em = parts[4].toInt();
            int cr_hrs = parts[5].toInt();
            QString name = parts[6];
            int CRN = parts[7].toInt();
            int max_cap = parts[8].toInt();
            QString dep = parts[9];
            teacher* t = dynamic_cast<teacher*>(findUser(parts[10]));
            course* c = new course(ds, sh, sm, eh, em, cr_hrs, name, CRN, max_cap, dep, t);
            t->addCourse(c);
            for(int i = 11; i < parts.size(); i++)
            {
                student* s = dynamic_cast<student*>(findUser(parts[11]));
                if(c->addStudent(s))
                {
                    s->register_course(c);
                }
            }
            coursesAvailable.push_back(c);
            QStringList part2 = bound[1].split(",");
            for(int i = 0; i < part2.size(); i++)
            {
                user* u = findUser(part2[i]);
                student* s = dynamic_cast<student*>(u);
                addToWaitList(c, s);
            }
        }
        else
        {
            QStringList parts = line.split(",");
            QString ds = parts[0];
            int sh = parts[1].toInt();
            int sm = parts[2].toInt();
            int eh = parts[3].toInt();
            int em = parts[4].toInt();
            int cr_hrs = parts[5].toInt();
            QString name = parts[6];
            int CRN = parts[7].toInt();
            int max_cap = parts[8].toInt();
            QString dep = parts[9];
            teacher* t = dynamic_cast<teacher*>(findUser(parts[10]));
            course* c = new course(ds, sh, sm, eh, em, cr_hrs, name, CRN, max_cap, dep, t);
            t->addCourse(c);
            for(int i = 11; i < parts.size(); i++)
            {
                student* s = dynamic_cast<student*>(findUser(parts[11]));
                if(c->addStudent(s))
                {
                    s->register_course(c);
                }
            }
            coursesAvailable.push_back(c);

        }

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

void MainWindow::saveCoursesToFile()
{
    QFile file("./courses.txt");
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "Error", "Cannot save courses file.");
        return;
    }

    QTextStream out(&file);
    for(course* c: coursesAvailable)
    {
        out << c->getDays() << "," << c->getStartingHour() << "," << c->getStartingMin() << "," << c->getEndingHour() << "," << c->getEndingMin()
            << "," << c->getCreditHours() << "," << c->getName() << "," << c->getCRN() << "," << c->getMaxCapacity() << "," << c->getDepartment() << ","
            << c->getTeacherAssigned()->getUsername();
        vector <student*> v = c->getStudentsEnrolled();
        for(student* s: v)
        {
            out << "," << s->getUsername() ;
        }
        int waitListSize = waitList[c].size();
        if(waitListSize > 0)
        {
            out << ";";
            for(int i = 0; i < waitListSize - 1; i++)
            {
                out << waitList[c][i]->getUsername() << ",";
            }
            out << waitList[c][waitListSize - 1]->getUsername();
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

void MainWindow::removeCourse(course* c)
{
    coursesAvailable.erase(::find(coursesAvailable.begin(), coursesAvailable.end(), c));
}

void MainWindow::deleteUser(user* u)
{
    registeredUsers.erase(::find(registeredUsers.begin(), registeredUsers.end(), u));
}

bool MainWindow::checkWaitlist(course* c)
{
    if(!waitList[c].empty())
    {
        c->addStudent(waitList[c].back());
        waitList[c].back()->register_course(c);
        waitList[c].pop_back();
        return true;
    }
    return false;
}

void MainWindow::addToWaitList(course* c, student* s)
{
    waitList[c].push_front(s);
}

bool MainWindow::isInWaitList(course* c, student* s)
{
    int sz = waitList[c].size();
    for(int i = 0; i < sz; i++)
    {
        if(waitList[c][i] == s)
        {
            return true;
        }
    }
    return false;
}

void MainWindow::removeFromWaitList(student* s)
{
    for(auto it = waitList.begin(); it != waitList.end(); it++)
    {
        auto it2 = ::find(it->second.begin(), it->second.end(), s);
        if(it2 != it->second.end())
        {
            it->second.erase(it2);
        }
    }

}
