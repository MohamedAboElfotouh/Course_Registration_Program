#include "courseregistration.h"
#include "ui_courseregistration.h"
#include <QPixmap>
#include <QPalette>
#include <QPainter>
#include "course.h"
#include <QStringList>
#include <QMessageBox>
#include "dashboard.h"

courseRegistration::courseRegistration(QWidget *parent , MainWindow * m , student *s)
    : QDialog(parent)
    , ui(new Ui::courseRegistration), mainWin(m), cur_student(s)
{
    ui->setupUi(this);
    vector <course*> courses_enrolled = cur_student->getCoursesEnrolled();
    int courses_num = mainWin->getCoursesNum();
    for(int i = 0; i < courses_num; i++)
    {
        course* c = mainWin->getCourse(i);
        if(::find(courses_enrolled.begin(), courses_enrolled.end(), c) == courses_enrolled.end())
        {
            ui->ListCourses->addItem(c->getName() + ", " + QString::number(c->getCRN()) + ", " + c->getDays() + " " + QString::number(c->getStartingHour()) + ":" +
                                     QString::number(c->getStartingMin()) + " to " + QString::number(c->getEndingHour()) + ":" + QString::number(c->getEndingMin()));
        }
    }
}

courseRegistration::~courseRegistration()
{
    delete ui;
}

void courseRegistration::on_Back_clicked()
{
    dashboard* Dashboard = new dashboard(cur_student, parentWidget()->parentWidget(), mainWin);
    hide();
    Dashboard->show();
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

void courseRegistration::on_RegisterButton_clicked()
{
    QString cur_text = ui->ListCourses->currentText();
    QStringList parts = cur_text.split(",");
    int CRN = parts[1].toInt();
    course * c = mainWin->findCourse(CRN);


    int start1 = c->getStartingHour() * 60 + c->getStartingMin();
    int end1 = c->getEndingHour() * 60 + c->getEndingMin();
    QString days1 = c->getDays();


    std::vector<course*> enrolledCourses = cur_student->getCoursesEnrolled();

    for (course* enrolled : enrolledCourses)
    {
        int start2 = enrolled->getStartingHour() * 60 + enrolled->getStartingMin();
        int end2 = enrolled->getEndingHour() * 60 + enrolled->getEndingMin();
        QString days2 = enrolled->getDays();

        bool daysOverlap = false;
        for (QChar ch1 : days1)
        {
            if (days2.contains(ch1))
            {
                daysOverlap = true;
                break;
            }
        }


        if (daysOverlap && !(end1 <= start2 || end2 <= start1))
        {
            QMessageBox::warning(this, "Time Conflict",
                                 "This course conflicts with another you're already enrolled in.");
            return;
        }
    }


    if(c->addStudent(cur_student))
    {
        cur_student->register_course(c);
        QMessageBox::information(this, "Done", "You've registered successfully.");
        mainWin->saveCoursesToFile();
    }
    else
    {
        if(!mainWin->isInWaitList(c, cur_student))
        {
            mainWin->addToWaitList(c, cur_student);
            QMessageBox::information(this, "WaitListed", "You've been waitlisted.");
            mainWin->saveCoursesToFile();
        }
        else
        {
            QMessageBox::information(this, "Already WaitListed", "You're already waitlisted.");
        }
    }
    dashboard* Dashboard = new dashboard(cur_student, parentWidget()->parentWidget(), mainWin);
    hide();
    Dashboard->show();
}

