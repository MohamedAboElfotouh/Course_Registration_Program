#include "coursemanagement.h"
#include "ui_coursemanagement.h"
#include <QPixmap>
#include <QPalette>
#include "teacher.h"
#include <QString>
courseManagement::courseManagement(MainWindow* m, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::courseManagement), mainWin(m)
{
    ui->setupUi(this);
    QPixmap backgroundImage(":/Images/Background_image.jpg");
    QPalette palette;
    palette.setBrush(QPalette::Window, QBrush(backgroundImage));
    this->setAutoFillBackground(true);
    this->setPalette(palette);
    curRowNum = 0;
    int rowSize = mainWin->getCoursesNum();
    ui->courseTableWidget->setRowCount(rowSize);
    ui->courseTableWidget->setColumnWidth(1, 200);
    ui->courseTableWidget->setColumnWidth(2, 200);
    ui->courseTableWidget->setColumnWidth(5, 200);
    ui->courseTableWidget->setColumnWidth(7, 150);
    for(curRowNum; curRowNum < rowSize; curRowNum++)
    {
        course *c = mainWin->getCourse(curRowNum);
        enterNewRow(c, curRowNum);
    }
}
void courseManagement::enterNewRow(course* c, int rowNum)
{
    ui->courseTableWidget->setItem(rowNum, 0, new QTableWidgetItem(QString::number(c->getCRN())));
    ui->courseTableWidget->setItem(rowNum, 1, new QTableWidgetItem(c->getName()));
    ui->courseTableWidget->setItem(rowNum, 2, new QTableWidgetItem(c->getTeacherAssigned()->getFirstName() + " " + c->getTeacherAssigned()->getLastName()));
    ui->courseTableWidget->setItem(rowNum, 3, new QTableWidgetItem(QString::number(c->getCreditHours())));
    ui->courseTableWidget->setItem(rowNum, 4, new QTableWidgetItem(QString::number(c->getStartingHour()) + ":" + QString::number(c->getStartingMin()) + " to " + QString::number(c->getEndingHour()) + ":" + QString::number(c->getEndingMin())));
    ui->courseTableWidget->setItem(rowNum, 5, new QTableWidgetItem(c->getDepartment()));
    ui->courseTableWidget->setItem(rowNum, 6, new QTableWidgetItem(QString::number(c->getCurrentCapacity())));
    ui->courseTableWidget->setItem(rowNum, 7, new QTableWidgetItem(QString::number(c->getMaxCapacity())));
}
courseManagement::~courseManagement()
{
    delete ui;
}
