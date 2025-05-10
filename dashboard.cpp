#include "dashboard.h"
#include "ui_dashboard.h"
#include "courseregistration.h"
#include <QPalette>
#include <QPixmap>
dashboard::dashboard(QString firstName, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::dashboard)
{
    ui->setupUi(this);

    ui->welcomeLabel->setText("Welcome, " + firstName);
    QPixmap backgroundImage(":/Images/Background_image.jpg");
    QPalette palette;
    palette.setBrush(QPalette::Window, QBrush(backgroundImage));
    this->setAutoFillBackground(true);
    this->setPalette(palette);
}

dashboard::~dashboard()
{
    delete ui;
}

void dashboard::on_Back_clicked()
{
    hide();
    parentWidget()->show();
}


void dashboard::on_RegisterOrDrop_clicked()
{
    courseRegistration* Register = new courseRegistration(this);
    hide();
    Register->show();
}

