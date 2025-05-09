#include "adminwindow.h"
#include "ui_adminwindow.h"
#include <QMessageBox>
#include "mainwindow.h"
#include "teacher.h"
#include <QtDebug>
#include "coursecreation.h"

adminWindow::adminWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::adminWindow)
{
    ui->setupUi(this);
    MainWindow *mainWin = qobject_cast<MainWindow*>(this->parent()->parent());
    curRowNum = 1;
    int rowSize = mainWin->getUserNum() + 1;
    ui->usersTableWidget->setRowCount(rowSize);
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

void adminWindow::enterNewRow(user *u, int rowNum)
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
    else {
        student* s = dynamic_cast<student*>(u);
        DeptOrMajor = s->getMajor();
    }
    ui->usersTableWidget->setItem(rowNum, 5, new QTableWidgetItem(DeptOrMajor));
}
adminWindow::~adminWindow()
{
    delete ui;
}

void adminWindow::on_backPushButton_clicked()
{
    hide();
    parentWidget()->show();
}

bool adminWindow::validateData(QString username, QString password)
{
    MainWindow *mainWin = qobject_cast<MainWindow*>(this->parent()->parent());
    return (username != "admin") && (password.size() >= 8) && !(mainWin->findUser(username));
}



void adminWindow::on_createCourseBackPushButton_clicked()
{
    courseCreation *createCourse = new courseCreation(this);
    hide();
    createCourse->show();
}


void adminWindow::on_Register_clicked()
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
                MainWindow *mainWin = qobject_cast<MainWindow*>(this->parent()->parent());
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
                MainWindow *mainWin = qobject_cast<MainWindow*>(this->parent()->parent());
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

