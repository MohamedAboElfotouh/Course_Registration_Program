#include "courseregistration.h"
#include "ui_courseregistration.h"
#include <QPixmap>
#include <QPalette>
#include <QPainter>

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

void courseRegistration::paintEvent(QPaintEvent *event) {

    QPainter painter(this);
    QPixmap pixmap(":/Images/Background_image.jpg");
    painter.drawPixmap(this->rect(), pixmap);
    painter.fillRect(this->rect(), QColor(255, 255, 255, 50));
    QPixmap scaled = pixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    painter.drawPixmap(0, 0, scaled);
    QDialog::paintEvent(event);
}
