#include "coursedrop.h"
#include "ui_coursedrop.h"
#include "dashboard.h"
#include <QPainter>

coursedrop::coursedrop(MainWindow* m,student* s, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::coursedrop), cur_student(s), mainWin(m)
{
    ui->setupUi(this);
    vector <course*> courses_enrolled = cur_student->getCoursesEnrolled();
    for(course* c: courses_enrolled)
    {
        ui->ListCourses->addItem(c->getName() + ", " + QString::number(c->getCRN()) + ", " + c->getDays() + " " + QString::number(c->getStartingHour()) + ":" +
                                 QString::number(c->getStartingMin()) + " to " + QString::number(c->getEndingHour()) + ":" + QString::number(c->getEndingMin()));
    }
}

coursedrop::~coursedrop()
{
    delete ui;
}

void coursedrop::on_Drop_clicked()
{
    QString cur_text = ui->ListCourses->currentText();
    QStringList parts = cur_text.split(",");
    int CRN = parts[1].toInt();
    course * c = mainWin->findCourse(CRN);
    cur_student->drop_course(c);
    c->dropStudent(cur_student);
    mainWin->checkWaitlist(c);
    mainWin->saveCoursesToFile();
    dashboard* Dashboard = new dashboard(cur_student, parentWidget()->parentWidget(), mainWin);
    hide();
    Dashboard->show();
}


void coursedrop::on_Back_clicked()
{
    dashboard* Dashboard = new dashboard(cur_student, parentWidget()->parentWidget(), mainWin);
    hide();
    Dashboard->show();
}

void coursedrop::paintEvent(QPaintEvent *event) {

    QPainter painter(this);
    QPixmap pixmap(":/Images/Background_image.jpg");
    painter.drawPixmap(this->rect(), pixmap);
    painter.fillRect(this->rect(), QColor(255, 255, 255, 50));
    QPixmap scaled = pixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    painter.drawPixmap(0, 0, scaled);
    QDialog::paintEvent(event);
}


