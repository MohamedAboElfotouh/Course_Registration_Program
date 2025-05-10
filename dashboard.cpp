#include "dashboard.h"
#include "ui_dashboard.h"
#include "courseregistration.h"
dashboard::dashboard(QString firstName, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::dashboard)
{
    ui->setupUi(this);

    ui->welcomeLabel->setText("Welcome, " + firstName);
    this->setStyleSheet("background-image: url(:/Images/Background_image.jpg); background-repeat: no-repeat; background-position: center;");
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

