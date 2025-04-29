#include "adminwindow.h"
#include "ui_adminwindow.h"
#include <QMessageBox>
#include "mainwindow.h"
#include <QtDebug>

adminWindow::adminWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::adminWindow)
{
    ui->setupUi(this);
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


void adminWindow::on_registerStudentPushButton_clicked()
{
    bool missingInfo = ui->usernameStudentLineEdit->text().isEmpty() || ui->passwordStudentLineEdit->text().isEmpty()
    || ui->firstNameStudentLineEdit->text().isEmpty() || ui->lastNameStudentLineEdit->text().isEmpty();
    if(missingInfo)
    {
        QMessageBox::warning(this, "Error", "Please fill in all required fields.");
    }
    else
    {

        QString username = ui->usernameStudentLineEdit->text();
        QString password = ui->passwordStudentLineEdit->text();
        QString firstName = ui->firstNameStudentLineEdit->text();
        QString lastName = ui->lastNameStudentLineEdit->text();
        MainWindow *mainWin = qobject_cast<MainWindow*>(this->parent()->parent());
        QString cur_id = QString::number(mainWin->nxt_id);
        student s(username,cur_id ,password, firstName, lastName);
        mainWin->addStudent(s);
        QMessageBox::information(this, "Done", "Student added.");
        mainWin->nxt_id++;
    }
}


void adminWindow::on_registerTeacherPushButton_clicked()
{
    bool missingInfo = ui->usernameTeacherLineEdit->text().isEmpty() || ui->passwordTeacherLineEdit->text().isEmpty()
    || ui->firstNameTeacherLineEdit->text().isEmpty() || ui->lastNameTeacherLineEdit->text().isEmpty();
    if(missingInfo)
    {
        QMessageBox::warning(this, "Error", "Please fill in all required fields.");
    }
    else
    {

        QString username = ui->usernameTeacherLineEdit->text();
        QString password = ui->passwordTeacherLineEdit->text();
        QString firstName = ui->firstNameTeacherLineEdit->text();
        QString lastName = ui->lastNameTeacherLineEdit->text();
        QString department = ui->departmentComboBox->currentText();
        MainWindow *mainWin = qobject_cast<MainWindow*>(this->parent()->parent());
        QString cur_id = QString::number(mainWin->nxt_id);
        teacher t(username,cur_id ,password, firstName, lastName, department);
        mainWin->addTeacher(t);
        QMessageBox::information(this, "Done", "Teacher added.");
        mainWin->nxt_id++;
    }
}

