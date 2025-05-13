#include "reports.h"
#include "ui_reports.h"
#include <QPainter>
#include "mainwindow.h"
#include "student.h"
#include "teacher.h"
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QPainter>

reports::reports(QWidget *parent,user* u,MainWindow*m)
    : QDialog(parent)
    , ui(new Ui::reports),u(u),mainWin(m)
{
    ui->setupUi(this);
    updatereportstable();
    connect(ui->exportButton, &QPushButton::clicked, this, &reports::on_exportButton_clicked);

}

reports::~reports()
{
    delete ui;
}

void reports::paintEvent(QPaintEvent *event) {

    QPainter painter(this);
    QPixmap pixmap(":/Images/Background_image.jpg");
    painter.drawPixmap(this->rect(), pixmap);
    painter.fillRect(this->rect(), QColor(255, 255, 255, 50));
    QPixmap scaled = pixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    painter.drawPixmap(0, 0, scaled);
    QDialog::paintEvent(event);
}

void reports::updatereportstable()
{

    if (!ui->reportTable) return;


    ui->reportTable->clear();

    if (u->getRole() == "Student") {
        student *s = dynamic_cast<student*>(u);
        if (!s) return; // Safety check

        vector<course*> coursesEnrolled = s->getCoursesEnrolled();

        ui->reportTable->setColumnCount(6);
        QStringList headers = {"CRN", "Course Name", "Instructor", "Credit Hours", "Department", "Schedule"};
        ui->reportTable->setHorizontalHeaderLabels(headers);
        ui->reportTable->setRowCount(static_cast<int>(coursesEnrolled.size()));

        for (int i = 0; i < static_cast<int>(coursesEnrolled.size()); i++) {
            course *c = coursesEnrolled[i];
            if (!c) continue;
            ui->reportTable->setItem(i, 0, new QTableWidgetItem(QString::number(c->getCRN())));
            ui->reportTable->setItem(i, 1, new QTableWidgetItem(c->getName()));
            ui->reportTable->setItem(i, 2, new QTableWidgetItem(c->getTeacherAssigned()->getFirstName() + " " + c->getTeacherAssigned()->getLastName()));
            ui->reportTable->setItem(i, 3, new QTableWidgetItem(QString::number(c->getCreditHours())));
            ui->reportTable->setItem(i, 4, new QTableWidgetItem(c->getDepartment()));
            ui->reportTable->setItem(i, 5, new QTableWidgetItem(c->getDays() + " " + QString::number(c->getStartingHour()) + ":" + QString::number(c->getStartingMin()) + " to " + QString::number(c->getEndingHour()) + ":" + QString::number(c->getEndingMin())));
        }
    }
    else if (u->getRole() == "Teacher") {
        teacher *t = dynamic_cast<teacher*>(u);
        if (!t) return;


        vector<course*> allCourses = mainWin->coursesAvailable;


        vector<course*> teacherCourses;
        for (course* c : allCourses) {

            if (c && c->getTeacherAssigned() == t) {
                teacherCourses.push_back(c);
            }
        }

        int workload = static_cast<int>(teacherCourses.size());
        // Credit Hours


        ui->reportTable->setColumnCount(4);
        QStringList headers = {"Course Name", "Department", "CRN", "Number of Students"};
        ui->reportTable->setHorizontalHeaderLabels(headers);
        ui->reportTable->setRowCount(workload);

        for (int i = 0; i < workload; i++) {
            course *c = teacherCourses[i];
            if (!c) continue;
            ui->reportTable->setItem(i, 0, new QTableWidgetItem(c->getName()));
            ui->reportTable->setItem(i, 1, new QTableWidgetItem(c->getDepartment()));
            ui->reportTable->setItem(i, 2, new QTableWidgetItem(QString::number(c->getCRN())));
            ui->reportTable->setItem(i, 3, new QTableWidgetItem(QString::number(c->getCurrentCapacity())));
        }
    }
    ui->reportTable->setColumnWidth(0, 180); // Course Name
    ui->reportTable->setColumnWidth(1, 300); // Current Capacity
    ui->reportTable->setColumnWidth(2, 180); // Max Capacity
    ui->reportTable->setColumnWidth(3, 180);
}






    void reports::on_exportButton_clicked()
    {

        QString fileName = QFileDialog::getSaveFileName(this, "Export Report", "", "CSV Files (*.csv);;Text Files (*.txt)");
        if (fileName.isEmpty())
            return;

        QFile file(fileName);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QMessageBox::warning(this, "Export Error", "Failed to open file for writing.");
            return;
        }

        QTextStream out(&file);
        QStringList headers;
        for (int col = 0; col < ui->reportTable->columnCount(); ++col) {
            headers << ui->reportTable->horizontalHeaderItem(col)->text();
        }
        out << headers.join(",") << "\n";
        for (int row = 0; row < ui->reportTable->rowCount(); ++row) {
            QStringList rowContents;
            for (int col = 0; col < ui->reportTable->columnCount(); ++col) {
                QTableWidgetItem* item = ui->reportTable->item(row, col);
                rowContents << (item ? item->text() : "");
            }
            out << rowContents.join(",") << "\n";
        }

        file.close();
        QMessageBox::information(this, "Export Success", "Report exported successfully.");


}



void reports::on_backReport_clicked()
{
    hide();
    parentWidget()->show();
}


