#include "login.h"
#include "ui_login.h"
#include <QMessageBox>
#include "mainwindow.h"
#include <QtDebug>
#include "adminwindow.h"
#include "dashboard.h"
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
            user *u = mainWin->findUser(username);
            if(u && u->getPassword() == password)
            {
                QString userRole = u->getRole();
                QMessageBox::information(this, "Successful", userRole + " logged in.");

                Dashboard *dashboard = new Dashboard(u->getFirstName(), nullptr);
                hide();
                dashboard->show();
            }
            else
            {
                QMessageBox::warning(this, "Error", "The username or password is incorrect.");
            }
        }
    }
}

