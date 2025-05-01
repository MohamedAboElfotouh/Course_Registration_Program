#include "courseregistration.h"
#include "ui_courseregistration.h"

courseRegistration::courseRegistration(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::courseRegistration)
{
    ui->setupUi(this);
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

