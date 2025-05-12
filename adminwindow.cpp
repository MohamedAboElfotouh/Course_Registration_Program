#include "adminwindow.h"
#include "ui_adminwindow.h"
#include <QMessageBox>
#include "student.h"
#include "teacher.h"
#include <QtDebug>
#include "coursecreation.h"
#include <QPixmap>
#include <QPalette>
#include "coursemanagement.h"
#include <QPainter>
#include <QDialog>
adminwindow::adminwindow(MainWindow* m, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::adminwindow), mainWin(m)
{
    ui->setupUi(this);

    curRowNum = 1;
    int rowSize = mainWin->getUserNum() + 1;
    ui->usersTableWidget->setRowCount(rowSize);
    ui->usersTableWidget->setColumnWidth(5, 220);
    ui->usersTableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    user *adminPtr = &(mainWin->admin);
    enterNewRow(adminPtr, 0);
    mainWin->nxt_id++;
    for(curRowNum; curRowNum < rowSize; curRowNum++)
    {
        user *u = mainWin->getUser(curRowNum - 1);
        enterNewRow(u, curRowNum);
        mainWin->nxt_id++;
    }

    ui->Major->hide();
    ui->Department->hide();


    connect(ui->Student, &QRadioButton::toggled, this, [=](bool checked){
        if (checked) {
            ui->Major->show();
            ui->Department->hide();
        }
    });

    connect(ui->Teacher, &QRadioButton::toggled, this, [=](bool checked){
        if (checked) {
            ui->Department->show();
            ui->Major->hide();
        }
    });


}

void adminwindow::enterNewRow(user *u, int rowNum)
{
    ui->usersTableWidget->setItem(rowNum, 0, new QTableWidgetItem(u->getUsername()));
    ui->usersTableWidget->setItem(rowNum, 1, new QTableWidgetItem(u->getFirstName()));
    ui->usersTableWidget->setItem(rowNum, 2, new QTableWidgetItem(u->getLastName()));
    ui->usersTableWidget->setItem(rowNum, 3, new QTableWidgetItem(u->getID()));
    ui->usersTableWidget->setItem(rowNum, 4, new QTableWidgetItem(u->getRole()));

    QString DeptOrMajor = "";
    if (u->getRole() == "Teacher") {
        teacher* t = dynamic_cast<teacher*>(u);
        DeptOrMajor = t->getDepartment();
    }
    else if (u->getRole() == "Student"){
        student* s = dynamic_cast<student*>(u);
        DeptOrMajor = s->getMajor();
    }
    ui->usersTableWidget->setItem(rowNum, 5, new QTableWidgetItem(DeptOrMajor));
}
adminwindow::~adminwindow()
{
    delete ui;
}

void adminwindow::on_backPushButton_clicked()
{
    hide();
    parentWidget()->show();
}

bool adminwindow::validateData(QString username, QString password)
{
    return (username != "admin") && (password.size() >= 8) && !(mainWin->findUser(username));
}



void adminwindow::on_createCourseBackPushButton_clicked()
{
    courseCreation *createCourse = new courseCreation(mainWin, this);
    hide();
    createCourse->show();
}


void adminwindow::on_Register_clicked()
{
    if(ui->Teacher->isChecked())
    {
        bool missingInfo = ui->UsernameLineEdit->text().isEmpty() || ui->PasswordLineEdit->text().isEmpty() ||
                           ui->FirstNameLineEdit->text().isEmpty() ||  ui->LastNameLineEdit->text().isEmpty();
        if(missingInfo)
        {
            QMessageBox::warning(this, "Error", "Please fill in all required fields.");
        }
        else
        {

            QString username = ui->UsernameLineEdit->text();
            QString password = ui->PasswordLineEdit->text();
            QString firstName = ui->FirstNameLineEdit->text();
            QString lastName = ui->LastNameLineEdit->text();
            QString department = ui->Department->currentText();
            if(validateData(username, password))
            {
                QString cur_id = QString::number(mainWin->nxt_id);
                teacher* t = new teacher(username,cur_id ,password, firstName, lastName, "Teacher", department);
                user* u = t;
                mainWin->addUser(u);
                QMessageBox::information(this, "Done", "Teacher added.");
                mainWin->nxt_id++;
                ui->usersTableWidget->setRowCount(ui->usersTableWidget->rowCount() + 1);
                enterNewRow(u, curRowNum);
                curRowNum++;
                mainWin->saveUsersToFile();
            }
            else
            {
                QMessageBox::warning(this, "Error", "Username already exists or password length is insuffiecient. (8 characters minimum.)");
            }
        }
    }

    else if(ui->Student->isChecked()){

        bool missingInfo = ui->UsernameLineEdit->text().isEmpty() || ui->PasswordLineEdit->text().isEmpty() ||
                           ui->FirstNameLineEdit->text().isEmpty() ||  ui->LastNameLineEdit->text().isEmpty();
        if(missingInfo)
        {
            QMessageBox::warning(this, "Error", "Please fill in all required fields.");
        }
        else
        {

            QString username = ui->UsernameLineEdit->text();
            QString password = ui->PasswordLineEdit->text();
            QString firstName = ui->FirstNameLineEdit->text();
            QString lastName = ui->LastNameLineEdit->text();
            QString Major = ui ->Major->currentText();
            if(validateData(username, password))
            {
                QString cur_id = QString::number(mainWin->nxt_id);
                student* s = new student(username,cur_id ,password, firstName, lastName, "Student" , Major);
                user *u = s;
                mainWin->addUser(u);
                QMessageBox::information(this, "Done", "Student added.");
                mainWin->nxt_id++;
                ui->usersTableWidget->setRowCount(ui->usersTableWidget->rowCount() + 1);
                enterNewRow(u, curRowNum);
                curRowNum++;
                mainWin->saveUsersToFile();
            }
            else
            {
                QMessageBox::warning(this, "Error", "Username already exists or password length is insuffiecient. (8 characters minimum.");
            }
        }

    }

    else{
        QMessageBox::warning(this, "Error", "Please Choose eithet teacher or Student :");
    }

}


void adminwindow::on_manageCoursesBackPushButton_clicked()
{
    courseManagement* courseManager = new courseManagement(mainWin, this);
    hide();
    courseManager->show();
}

void adminwindow::paintEvent(QPaintEvent *event) {

    QPainter painter(this);
    QPixmap pixmap(":/Images/Background_image.jpg");
    painter.drawPixmap(this->rect(), pixmap);
    painter.fillRect(this->rect(), QColor(255, 255, 255, 50));
    QPixmap scaled = pixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    painter.drawPixmap(0, 0, scaled);
    QDialog::paintEvent(event);
}
