#include "coursemanagement.h"
#include "ui_coursemanagement.h"

courseManagement::courseManagement(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::courseManagement)
{
    ui->setupUi(this);
    this->setStyleSheet("background-image: url(:/Images/Background_image.jpg); background-repeat: no-repeat; background-position: center;");
}

courseManagement::~courseManagement()
{
    delete ui;
}
