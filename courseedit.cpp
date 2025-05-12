#include "courseedit.h"
#include "ui_courseedit.h"
#include "teacher.h"
#include <QMessageBox>
#include <QPainter>
#include "coursemanagement.h"

courseEdit::courseEdit(course* c, MainWindow* m, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::courseEdit), edited_course(c), mainWin(m)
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

    fillOldData();
}

void courseEdit::fillTeacherCombobox()
{
    ui->instructorNameComboBox->clear();
    for(teacher* t: teachers_vector)
    {
        ui->instructorNameComboBox->addItem(t->getUsername() + " '" + t->getFirstName() + " " + t->getLastName() + "' (" + t->getDepartment() + ")");
    }
}

void courseEdit::fillOldData()
{
    ui->CRNSpinBox->setValue(edited_course->getCRN());
    ui->courseNameLineEdit->setText(edited_course->getName());
    ui->instructorNameComboBox->setCurrentText(edited_course->getTeacherAssigned()->getUsername() + " '" + edited_course->getTeacherAssigned()->getFirstName()
                                               + " " + edited_course->getTeacherAssigned()->getLastName() + "' (" + edited_course->getTeacherAssigned()->getDepartment() + ")");
    ui->startingHourspinBox->setValue(edited_course->getStartingHour());
    ui->startingMinSpinBox->setValue(edited_course->getStartingMin());
    ui->endingHourspinBox->setValue(edited_course->getEndingHour());
    ui->endingMinSpinBox->setValue(edited_course->getEndingMin());
    ui->creditHoursSpinBox->setValue(edited_course->getCreditHours());
    ui->maxCapacityLineEdit->setText(QString::number(edited_course->getMaxCapacity()));
    ui->departmentComboBox->setCurrentText(edited_course->getDepartment());
    if(edited_course->getDays().size() == 1)
    {
        ui->oneDayRadioButton->setChecked(true);
        ui->twoDayRadioButton->setChecked(false);
        ui->oneDayComboBox->setCurrentText(edited_course->getDays());
    }
    else
    {
        ui->oneDayRadioButton->setChecked(false);
        ui->twoDayRadioButton->setChecked(true);
        ui->twoDayComboBox->setCurrentText(edited_course->getDays());
    }
}
courseEdit::~courseEdit()
{
    delete ui;
}

void courseEdit::on_editCoursePushButton_clicked()
{
    bool missingInfo = ui->maxCapacityLineEdit->text().isEmpty() || (!ui->oneDayRadioButton->isChecked() && !ui->twoDayRadioButton->isChecked()) || ui->courseNameLineEdit->text().isEmpty();
    course* h = mainWin->findCourse(ui->CRNSpinBox->value());
    if(missingInfo)
    {
        QMessageBox::warning(this, "Error", "Please fill in all required fields.");
    }
    else if(!ui->instructorNameComboBox->currentText().contains(ui->departmentComboBox->currentText()))
    {
        QMessageBox::warning(this, "Error", "The instructor chosen does not work in the department chosen.");
    }
    else if(h && h != edited_course)
    {
        QMessageBox::warning(this, "Error", "This CRN already exists.");
    }
    else
    {
        QString days;
        if(ui->twoDayRadioButton->isChecked())
        {
            days = ui->twoDayComboBox->currentText();
        }
        else
        {
            days = ui->oneDayComboBox->currentText();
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
            mainWin->removeCourse(edited_course);
            mainWin->addCourse(c);
            mainWin->saveCoursesToFile();
            courseManagement* courseManager = new courseManagement(mainWin, parentWidget()->parentWidget());
            hide();
            courseManager->show();
        }
    }
}


void courseEdit::on_backPushButton_clicked()
{
    hide();
    parentWidget()->show();
}

void courseEdit::paintEvent(QPaintEvent *event) {

    QPainter painter(this);
    QPixmap pixmap(":/Images/Background_image.jpg");
    painter.drawPixmap(this->rect(), pixmap);
    painter.fillRect(this->rect(), QColor(255, 255, 255, 50));
    QPixmap scaled = pixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    painter.drawPixmap(0, 0, scaled);
    QDialog::paintEvent(event);
}
