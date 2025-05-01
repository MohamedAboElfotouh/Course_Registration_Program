#include "coursecreation.h"
#include "ui_coursecreation.h"

CourseCreation::CourseCreation(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CourseCreation)
{
    ui->setupUi(this);
}

CourseCreation::~CourseCreation()
{
    delete ui;
}
