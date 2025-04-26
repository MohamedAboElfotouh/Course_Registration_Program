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

