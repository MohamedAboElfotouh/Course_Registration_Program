#include "coursemanagement.h"
#include "ui_coursemanagement.h"

courseManagement::courseManagement(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::courseManagement)
{
    ui->setupUi(this);
}

courseManagement::~courseManagement()
{
    delete ui;
}
