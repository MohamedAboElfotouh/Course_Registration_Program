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
#include <QRegularExpression>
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
    for(curRowNum; curRowNum < rowSize; curRowNum++)
    {
        user *u = mainWin->getUser(curRowNum - 1);
        enterNewRow(u, curRowNum);
        if(mainWin->nxt_id <= u->getID().toInt())
        {
            mainWin->nxt_id = u->getID().toInt() + 1;
        }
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

bool adminwindow::isValidUsername(const QString& username)
{
    QRegularExpression re("^[a-zA-Z0-9_-]+$");
    return re.match(username).hasMatch();
}

bool adminwindow::isValidPassword(const QString& password)
{
    return !password.contains(' ') || !password.contains(',') || !password.contains(';');
}

bool adminwindow::isValidName(const QString& name)
{
    QRegularExpression re("^[a-zA-Z]+$");
    return re.match(name).hasMatch();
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
        else if(!isValidUsername(ui->UsernameLineEdit->text()))
        {
            QMessageBox::warning(this, "Error", "Invalid username. It should only contain letters, numbers, dashes and underscores.");
        }
        else if(!isValidPassword(ui->PasswordLineEdit->text()))
        {
            QMessageBox::warning(this, "Error", "Invalid password. It should not contain commas, semi-colons and whitespace.");
        }
        else if(!isValidName(ui->FirstNameLineEdit->text()) || !isValidName(ui->LastNameLineEdit->text()))
        {
            QMessageBox::warning(this, "Error", "Invalid name. Both first and last names must contain only letters.");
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
        else if(!isValidUsername(ui->UsernameLineEdit->text()))
        {
            QMessageBox::warning(this, "Error", "Invalid username. It should only contain letters, numbers, dashes and underscores.");
        }
        else if(!isValidPassword(ui->PasswordLineEdit->text()))
        {
            QMessageBox::warning(this, "Error", "Invalid password. It should not contain commas and whitespace.");
        }
        else if(!isValidName(ui->FirstNameLineEdit->text()) || !isValidName(ui->LastNameLineEdit->text()))
        {
            QMessageBox::warning(this, "Error", "Invalid name. Both first and last names must contain only letters.");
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

void adminwindow::on_deleteUserPushButton_clicked()
{
    QList <QTableWidgetItem*> v = ui->usersTableWidget->selectedItems();
    if(v.empty())
    {
        QMessageBox::warning(this, "Error", "Please select a cell from the user you wish to delete.");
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
            QMessageBox::warning(this, "Error", "Please select cells from only one user to delete.");
        }
        else
        {
            if(ui->usersTableWidget->item(rowNum, 0)->text() == "admin")
            {
                QMessageBox::warning(this, "Error", "Cannot delete admin.");
            }
            else
            {
                user* u = mainWin->findUser(ui->usersTableWidget->item(rowNum, 0)->text());
                if(u->getRole() == "Teacher")
                {
                    teacher* t = dynamic_cast<teacher*>(u);
                    vector <course*> courses_taught = t->getCoursesTaught();
                    for(course* c: courses_taught)
                    {
                        vector <student*> students_enrolled = c->getStudentsEnrolled();
                        for(student* s: students_enrolled)
                        {
                            s->drop_course(c);
                        }
                        mainWin->removeCourse(c);
                    }
                    delete t;
                }
                else
                {
                    student* s = dynamic_cast<student*>(u);
                    vector <course*> courses_enrolled = s->getCoursesEnrolled();
                    for(course* c: courses_enrolled)
                    {
                        s->drop_course(c);
                        c->dropStudent(s);
                    }
                    mainWin->removeFromWaitList(s);
                    delete s;

                }
                mainWin->deleteUser(u);
                mainWin->saveUsersToFile();
                mainWin->saveCoursesToFile();
                hide();
                adminwindow* newAdminWindow = new adminwindow(mainWin, this->parentWidget());
                newAdminWindow->show();
            }
        }
    }
}

