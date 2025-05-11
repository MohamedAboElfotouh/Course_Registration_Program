#include "coursecreation.h"
#include "ui_coursecreation.h"
#include <QPixmap>
#include <QPalette>
#include "teacher.h"
#include <QIntValidator>
#include <QMessageBox>
#include "course.h"
#include <QDebug>
#include <QPainter>
courseCreation::courseCreation(MainWindow* m, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::courseCreation), mainWin(m)
{
    ui->setupUi(this);
    teachers_vector = mainWin->getTeachers();

    fillTeacherCombobox();
    ui->oneDayLabel->hide();
    ui->oneDayComboBox->hide();
    ui->twoDayLabel->hide();
    ui->twoDayComboBox->hide();
    ui->maxCapacityLineEdit->setValidator(new QIntValidator(this));

    connect(ui->oneDayRadioButton, &QRadioButton::toggled, this, [=](bool checked){
        if (checked) {
            ui->oneDayLabel->show();
            ui->oneDayComboBox->show();
            ui->twoDayLabel->hide();
            ui->twoDayComboBox->hide();
        }
    });

    connect(ui->twoDayRadioButton, &QRadioButton::toggled, this, [=](bool checked){
        if (checked) {
            ui->oneDayLabel->hide();
            ui->oneDayComboBox->hide();
            ui->twoDayLabel->show();
            ui->twoDayComboBox->show();
        }
    });
}

courseCreation::~courseCreation()
{
    delete ui;
}


void courseCreation::fillTeacherCombobox()
{
    ui->instructorNameComboBox->clear();
    for(teacher* t: teachers_vector)
    {
        ui->instructorNameComboBox->addItem(t->getUsername() + " '" + t->getFirstName() + " " + t->getLastName() + "' (" + t->getDepartment() + ")");
    }
}

void courseCreation::on_backPushButton_clicked()
{
    hide();
    parentWidget()->show();
}


void courseCreation::on_createCoursePushButton_clicked()
{
    bool missingInfo = ui->maxCapacityLineEdit->text().isEmpty() || (!ui->oneDayRadioButton->isChecked() && !ui->twoDayRadioButton->isChecked()) || ui->courseNameLineEdit->text().isEmpty();
    if(missingInfo)
    {
        QMessageBox::warning(this, "Error", "Please fill in all required fields.");
    }
    else if(!ui->instructorNameComboBox->currentText().contains(ui->departmentComboBox->currentText()))
    {
        QMessageBox::warning(this, "Error", "The instructor chosen does not work in the department chosen.");
    }
    else if(mainWin->findCourse(ui->CRNSpinBox->value()))
    {
        QMessageBox::warning(this, "Error", "This CRN already exists.");
    }
    else
    {
        vector <QChar> days;
        if(ui->twoDayRadioButton->isChecked())
        {
            QString twoDays = ui->twoDayComboBox->currentText();
            days.push_back(twoDays.at(0)); days.push_back(twoDays[1]);
        }
        else
        {
            QString oneDay = ui->oneDayComboBox->currentText();
            days.push_back(oneDay.at(0));
        }
        int sh = ui->startingHourspinBox->value(), sm = ui->startingMinSpinBox->value(), eh = ui->endingHourspinBox->value(), em = ui->endingMinSpinBox->value();
        int cr_hrs = ui->creditHoursSpinBox->value(), max_cap = ui->maxCapacityLineEdit->text().toInt(), code = ui->CRNSpinBox->value();
        QString crs_name = ui->courseNameLineEdit->text(), dep = ui->departmentComboBox->currentText();
        teacher* t = nullptr;
        for(teacher* te: teachers_vector)
        {
            if(ui->instructorNameComboBox->currentText() == (te->getUsername() + " '" + te->getFirstName() + " " + te->getLastName() + "' (" + te->getDepartment() + ")"))
            {
                t = te;
                break;
            }
        }
        if(t)
        {
            course* c = new course(days, sh, sm, eh, em, cr_hrs, crs_name,code,max_cap,dep,t);
            mainWin->addCourse(c);
            QMessageBox::information(this, "Done", "Course Added.");
        }
    }
}

void courseCreation::paintEvent(QPaintEvent *event) {

    QPainter painter(this);
    QPixmap pixmap(":/Images/Background_image.jpg");
    painter.drawPixmap(this->rect(), pixmap);
    painter.fillRect(this->rect(), QColor(255, 255, 255, 50));
    QPixmap scaled = pixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    painter.drawPixmap(0, 0, scaled);
    QDialog::paintEvent(event);
}
