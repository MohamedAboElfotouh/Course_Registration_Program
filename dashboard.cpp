#include "dashboard.h"
#include "ui_dashboard.h"
#include "courseregistration.h"
#include <QPalette>
#include <QPixmap>
#include <QPainter>
dashboard::dashboard(QString firstName, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::dashboard)
{
    ui->setupUi(this);

    ui->welcomeLabel->setText("Welcome, " + firstName);


}

dashboard::~dashboard()
{
    delete ui;
}

void dashboard::on_Back_clicked()
{
    hide();
    parentWidget()->show();
}


void dashboard::on_RegisterOrDrop_clicked()
{
    courseRegistration* Register = new courseRegistration(this);
    hide();
    Register->show();
}
void dashboard::paintEvent(QPaintEvent *event) {

    QPainter painter(this);
    QPixmap pixmap(":/Images/Background_image.jpg");
    painter.drawPixmap(this->rect(), pixmap);
    painter.fillRect(this->rect(), QColor(255, 255, 255, 50));
    QPixmap scaled = pixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    painter.drawPixmap(0, 0, scaled);
    QDialog::paintEvent(event);
}
