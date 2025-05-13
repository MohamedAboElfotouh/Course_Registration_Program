#include "coursemanagement.h"
#include "ui_coursemanagement.h"
#include <QPixmap>
#include <QPalette>
#include "teacher.h"
#include <QString>
#include <QList>
#include <QMessageBox>
#include "courseedit.h"
#include <QPainter>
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
    ui->courseTableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    for(curRowNum; curRowNum < rowSize; curRowNum++)
    {
        course *c = mainWin->getCourse(curRowNum);
        enterNewRow(c, curRowNum);
    }

    connect(ui->searchLineEdit, &QLineEdit::textChanged, this, &courseManagement::filterTable);
}

void courseManagement::filterTable(const QString &query)
{
    int rowsNum = ui->courseTableWidget->rowCount();
    int colNum = ui->courseTableWidget->columnCount();
    const QString searchText = query.trimmed().toLower();
    for(int i = 0; i < rowsNum; i++)
    {
        bool found = false;
        for(int j = 0; j < colNum; j++)
        {
            QTableWidgetItem *item = ui->courseTableWidget->item(i, j);
            if(!item) continue;
            if(item && item->text().trimmed().toLower().contains(searchText))
            {
                found = true;
                break;
            }
        }
        ui->courseTableWidget->setRowHidden(i, !found);
    }
}
void courseManagement::enterNewRow(course* c, int rowNum)
{
    ui->courseTableWidget->setItem(rowNum, 0, new QTableWidgetItem(QString::number(c->getCRN())));
    ui->courseTableWidget->setItem(rowNum, 1, new QTableWidgetItem(c->getName()));
    ui->courseTableWidget->setItem(rowNum, 2, new QTableWidgetItem(c->getTeacherAssigned()->getFirstName() + " " + c->getTeacherAssigned()->getLastName()));
    ui->courseTableWidget->setItem(rowNum, 3, new QTableWidgetItem(QString::number(c->getCreditHours())));
    ui->courseTableWidget->setItem(rowNum, 4, new QTableWidgetItem(c->getDays() + " " + QString::number(c->getStartingHour()) + ":" + QString::number(c->getStartingMin()) + " to " + QString::number(c->getEndingHour()) + ":" + QString::number(c->getEndingMin())));
    ui->courseTableWidget->setItem(rowNum, 5, new QTableWidgetItem(c->getDepartment()));
    ui->courseTableWidget->setItem(rowNum, 6, new QTableWidgetItem(QString::number(c->getCurrentCapacity())));
    ui->courseTableWidget->setItem(rowNum, 7, new QTableWidgetItem(QString::number(c->getMaxCapacity())));
}
courseManagement::~courseManagement()
{
    delete ui;
}

void courseManagement::on_backPushButton_clicked()
{
    hide();
    parentWidget()->show();
}


void courseManagement::on_deleteCoursePushButton_clicked()
{
    QList <QTableWidgetItem*> v = ui->courseTableWidget->selectedItems();
    if(v.empty())
    {
        QMessageBox::warning(this, "Error", "Please select a cell from the course you wish to delete.");
    }
    else
    {
        int rowNum = v[0]->row();
        bool multipleRows = false;
        int selectedCells = v.size();
        for(int i = 1; i < selectedCells; i++)
        {
            if(v[i]->row() != rowNum)
            {
                multipleRows = true;
                break;
            }
        }
        if(multipleRows)
        {
            QMessageBox::warning(this, "Error", "Please select cells from only one course to delete.");
        }
        else
        {
            course* c = mainWin->findCourse(ui->courseTableWidget->item(rowNum, 0)->text().toInt());
            mainWin->removeCourse(c);
            teacher* t = c->getTeacherAssigned();
            t->removeCourse(c);
            mainWin->saveCoursesToFile();
            hide();
            courseManagement* newCourseManager = new courseManagement(mainWin, this->parentWidget());
            newCourseManager->show();
        }
    }
}


void courseManagement::on_editCoursePushButton_clicked()
{
    QList <QTableWidgetItem*> v = ui->courseTableWidget->selectedItems();
    if(v.empty())
    {
        QMessageBox::warning(this, "Error", "Please select a cell from the course you wish to delete.");
    }
    else
    {
        int rowNum = v[0]->row();
        bool multipleRows = false;
        int selectedCells = v.size();
        for(int i = 1; i < selectedCells; i++)
        {
            if(v[i]->row() != rowNum)
            {
                multipleRows = true;
                break;
            }
        }
        if(multipleRows)
        {
            QMessageBox::warning(this, "Error", "Please select cells from only one course to delete.");
        }
        else
        {
            course* c = mainWin->findCourse(ui->courseTableWidget->item(rowNum, 0)->text().toInt());
            courseEdit* courseEditor = new courseEdit(c, mainWin, this);
            courseEditor->show();
            hide();
        }
    }
}

void courseManagement::paintEvent(QPaintEvent *event) {

    QPainter painter(this);
    QPixmap pixmap(":/Images/Background_image.jpg");
    painter.drawPixmap(this->rect(), pixmap);
    painter.fillRect(this->rect(), QColor(255, 255, 255, 50));
    QPixmap scaled = pixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    painter.drawPixmap(0, 0, scaled);
    QDialog::paintEvent(event);
}

