#include "login.h"
#include "ui_login.h"
#include <QMessageBox>
#include "mainwindow.h"
#include <QtDebug>
#include "adminwindow.h"
login::login(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::login)
{
    ui->setupUi(this);
}

login::~login()
{
    delete ui;
}

void login::on_backPushButton_clicked()
{
    hide();
    parentWidget()->show();
}


void login::on_loginPushButton_clicked()
{
    bool missingInfo = ui->usernameLineEdit->text().isEmpty() || ui->passwordLineEdit->text().isEmpty();
    if(missingInfo)
    {
        QMessageBox::warning(this, "Error", "Please fill in all required fields.");
    }
    else
    {
        QString username = ui->usernameLineEdit->text();
        QString password = ui->passwordLineEdit->text();
        MainWindow *mainWin = qobject_cast<MainWindow*>(this->parent());
        if(username == mainWin->admin.getUsername() && password == mainWin->admin.getPassword())
        {
            adminWindow * Admin = new adminWindow(this);
            hide();
            Admin->show();
        }
        else
        {
            student *s = mainWin->findStudent(username);
            teacher *t = mainWin->findTeacher(username);
            if(s && s->getPassword() == password)
            {
                QMessageBox::information(this, "Successful", "Student logged in.");
            }
            else if(t && t->getPassword() == password)
            {
                QMessageBox::information(this, "Successful", "Teacher logged in");
            }
            else
            {
                qDebug() << mainWin->registeredTeachers[0].getUsername() << " " << mainWin->registeredTeachers[0].getPassword();
                QMessageBox::warning(this, "Error", "The username or password is incorrect.");
            }
        }
    }
}

