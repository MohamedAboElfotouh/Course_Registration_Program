#include "courseregistration.h"
#include "ui_courseregistration.h"
#include <QPixmap>
#include <QPalette>

courseRegistration::courseRegistration(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::courseRegistration)
{
    ui->setupUi(this);
    QPixmap backgroundImage(":/Images/Background_image.jpg");
    QPalette palette;
    palette.setBrush(QPalette::Window, QBrush(backgroundImage));
    this->setAutoFillBackground(true);
    this->setPalette(palette);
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

