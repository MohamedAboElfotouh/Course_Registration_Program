#include "courseregistration.h"
#include "ui_courseregistration.h"
#include <QPixmap>
#include <QPalette>
#include <QPainter>
#include "course.h"

courseRegistration::courseRegistration(QWidget *parent , MainWindow * m , )
    : QDialog(parent)
    , ui(new Ui::courseRegistration)
{
    ui->setupUi(this);
    mainWin = m;
    int n = mainWin->getCoursesNum();
    for ( int i = 0 ; i < n ; i++){
        if ()
        course * c = mainWin->getCourse(i);

    }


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
