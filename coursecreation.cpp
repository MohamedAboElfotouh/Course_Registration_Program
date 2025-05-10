#include "coursecreation.h"
#include "ui_coursecreation.h"

courseCreation::courseCreation(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::courseCreation)
{
    ui->setupUi(this);
    this->setStyleSheet("background-image: url(:/Images/Background_image.jpg); background-repeat: no-repeat; background-position: center;");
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

