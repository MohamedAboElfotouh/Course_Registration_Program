#include "courseregistration.h"
#include "ui_courseregistration.h"

courseRegistration::courseRegistration(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::courseRegistration)
{
    ui->setupUi(this);
    this->setStyleSheet("background-image: url(:/Images/Background_image.jpg); background-repeat: no-repeat; background-position: center;");
}

courseRegistration::~courseRegistration()
{
    delete ui;
}

void courseRegistration::on_Back_clicked()
{
    hide();
    parentWidget()->show();
}

