#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "login.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , admin("admin", "1", "12345", "Mohamed", "AboElfotouh", "Admin"), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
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
void MainWindow::on_loginPushButton_clicked()
{
    hide();
    login* Login = new login(this);
    Login->show();
}

int MainWindow::getUserNum()
{
    return registeredUsers.size();
}
void MainWindow::addUser(user* u) {
    registeredUsers.push_back(u);
}


user* MainWindow::findUser(const QString& username) {
    for (user* u : registeredUsers) {
        if (u && u->getUsername() == username) {
            return u;
        }
    }
    return nullptr;
}


