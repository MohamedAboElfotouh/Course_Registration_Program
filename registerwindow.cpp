#include "registerwindow.h"
#include "ui_registerwindow.h"
#include <QMessageBox>
#include "mainwindow.h"

registerWindow::registerWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::registerWindow)
{
    ui->setupUi(this);
}

registerWindow::~registerWindow()
{
    delete ui;
}

void registerWindow::on_backPushButton_clicked()
{
    hide();
    parentWidget()->show();
}


void registerWindow::on_registerPushButton_clicked()
{
    bool missingInfo = ui->usernameLineEdit->text().isEmpty() || ui->passwordLineEdit->text().isEmpty()
    || ui->firstNameLineEdit->text().isEmpty() || ui->lastNameLineEdit->text().isEmpty() || !(ui->studentRadioButton->isChecked() || ui->teacherRadioButton->isChecked());
    if(missingInfo)
    {
        QMessageBox::warning(this, "Error", "Please fill in all required fields.");
    }
    else
    {
        QString username = ui->usernameLineEdit->text();
        QString password = ui->passwordLineEdit->text();
        QString firstName = ui->firstNameLineEdit->text();
        QString lastName = ui->lastNameLineEdit->text();
        MainWindow *mainWin = qobject_cast<MainWindow*>(this->parent());
        QString cur_id = QString::number(mainWin->nxt_id);
        if(ui->studentRadioButton->isChecked())
        {
            student s(username,cur_id ,password, firstName, lastName);
            mainWin->addStudent(s);
            QMessageBox::information(this, "Done", "Student added."); //Should be replaced by going to dashboard later.
        }
        else
        {
            teacher t(username,cur_id ,password, firstName, lastName);
            mainWin->addTeacher(t);
            QMessageBox::information(this, "Done", "Teacher added."); //Should be replaced by going to dashboard later.
        }
        mainWin->nxt_id++;
    }

}

