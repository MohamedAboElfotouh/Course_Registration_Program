#include "dashboard.h"
#include "ui_dashboard.h"
#include "courseregistration.h"
#include <QPalette>
#include <QPixmap>
#include <QPainter>
#include "teacher.h"
#include "course.h"
#include "mainwindow.h"
#include "coursedrop.h"
#include "student.h"
#include "reports.h"
dashboard::dashboard(user *u, QWidget *parent,MainWindow *m)
    : QDialog(parent)
    , ui(new Ui::dashboard), mainWin(m), u(u)
{
    ui->setupUi(this);
    ui->courseInstructorTableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    if(u->getRole()=="Teacher")
    {
        ui->Drop->hide();
        ui->RegisterOrDrop->hide();
    }
    updateCourseInstructorTable();
    ui->welcomeLabel->setText("Welcome, " + u->getFirstName());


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
    student *s=dynamic_cast<student*> (u);
    courseRegistration* Register = new courseRegistration(this,mainWin,s);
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




void dashboard::updateCourseInstructorTable()
{
    int numCourses = mainWin->getCoursesNum();
    ui->courseInstructorTableWidget->setRowCount(numCourses);


    QStringList headers = {"Course Name", "Current Capacity", "Max Capacity", "Credit Hours", "Department", "CRN",
                           "Instructor Username","Instructor Workload"};
    ui->courseInstructorTableWidget->setColumnCount(headers.size());
    ui->courseInstructorTableWidget->setHorizontalHeaderLabels(headers);
    ui->courseInstructorTableWidget->setColumnWidth(0, 200); // Course Name
    ui->courseInstructorTableWidget->setColumnWidth(1, 100); // Current Capacity
    ui->courseInstructorTableWidget->setColumnWidth(2, 100); // Max Capacity
    ui->courseInstructorTableWidget->setColumnWidth(3, 80); // Credit Hours
    ui->courseInstructorTableWidget->setColumnWidth(4, 180); // Department
    ui->courseInstructorTableWidget->setColumnWidth(5, 90); // CRN
    ui->courseInstructorTableWidget->setColumnWidth(6, 120); // Instructor Username
    ui->courseInstructorTableWidget->setColumnWidth(7, 70);
    for (int i = 0; i < numCourses; ++i) {
        course* c = mainWin->getCourse(i);
        if (c) {
            ui->courseInstructorTableWidget->setItem(i, 0, new QTableWidgetItem(c->getName()));
            ui->courseInstructorTableWidget->setItem(i, 1, new QTableWidgetItem(QString::number(c->getCurrentCapacity())));
            ui->courseInstructorTableWidget->setItem(i, 2, new QTableWidgetItem(QString::number(c->getMaxCapacity())));
            ui->courseInstructorTableWidget->setItem(i, 3, new QTableWidgetItem(QString::number(c->getCreditHours())));
            QTableWidgetItem* departmentItem = new QTableWidgetItem(c->getDepartment());
            departmentItem->setToolTip(c->getDepartment());
            ui->courseInstructorTableWidget->setItem(i, 4, departmentItem);
            ui->courseInstructorTableWidget->setItem(i, 5, new QTableWidgetItem(QString::number(c->getCRN())));

            teacher* t = c->getTeacherAssigned();
            if (t) {
                ui->courseInstructorTableWidget->setItem(i, 6, new QTableWidgetItem(t->getUsername()));

                int workload = 0;
                for (int j = 0; j < numCourses; ++j) {
                    if (mainWin->getCourse(j)->getTeacherAssigned() == t) {
                        workload++;
                    }
                }
                ui->courseInstructorTableWidget->setItem(i, 7, new QTableWidgetItem(QString::number(workload)));
            } else {
                ui->courseInstructorTableWidget->setItem(i, 6, new QTableWidgetItem("No teacher"));
                ui->courseInstructorTableWidget->setItem(i, 7, new QTableWidgetItem("0"));
            }
        }
    }
    ui->courseLabel->setText("Total Courses: " + QString::number(numCourses));

}



void dashboard::on_Drop_clicked()
{
    student *s=dynamic_cast<student* > (u);
    coursedrop* drop = new coursedrop(mainWin,s, this);
    hide();
    drop->show();
}


void dashboard::on_pushButton_clicked()
{

}


void dashboard::on_reportsPush_clicked()
{
    reports *report=new reports(this,u,mainWin);
    hide();
    report->show();
}

