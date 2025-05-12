#include "login.h"
#include "ui_login.h"
#include <QMessageBox>
#include "mainwindow.h"
#include <QtDebug>
#include "adminwindow.h"
#include "dashboard.h"
#include <QPalette>
#include <QPixmap>
#include <QPainter>
login::login(MainWindow* m, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::login), mainWin(m)
{
    ui->setupUi(this);
    QPixmap backgroundImage(":/Images/Background_image.jpg");
    QPalette palette;
    palette.setBrush(QPalette::Window, QBrush(backgroundImage));
    this->setAutoFillBackground(true);
    this->setPalette(palette);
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
        if(username == mainWin->admin.getUsername() && password == mainWin->admin.getPassword())
        {
            adminwindow * Admin = new adminwindow(mainWin, this);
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

                dashboard *Dashboard = new dashboard(u->getFirstName(), this,mainWin);
                hide();
                Dashboard->show();
            }
            else
            {
                QMessageBox::warning(this, "Error", "The username or password is incorrect.");
            }
        }
    }
}

void login::paintEvent(QPaintEvent *event) {

    QPainter painter(this);
    QPixmap pixmap(":/Images/Background_image.jpg");
    painter.drawPixmap(this->rect(), pixmap);
    painter.fillRect(this->rect(), QColor(255, 255, 255, 50));
    QPixmap scaled = pixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    painter.drawPixmap(0, 0, scaled);
    QDialog::paintEvent(event);
}
