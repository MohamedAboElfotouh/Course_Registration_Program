#include "courseregistration.h"
#include "ui_courseregistration.h"

CourseRegistration::CourseRegistration(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CourseRegistration)
{
    ui->setupUi(this);
}

CourseRegistration::~CourseRegistration()
{
    delete ui;
}
