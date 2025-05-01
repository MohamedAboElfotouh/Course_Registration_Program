#include "coursecreation.h"
#include "ui_coursecreation.h"

courseCreation::courseCreation(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::courseCreation)
{
    ui->setupUi(this);
}

courseCreation::~courseCreation()
{
    delete ui;
}

void courseCreation::on_Back_clicked()
{
    hide();
    parentWidget()->show();
}

