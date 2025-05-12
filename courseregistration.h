#ifndef COURSEREGISTRATION_H
#define COURSEREGISTRATION_H

#include <QDialog>
#include "mainwindow.h"
#include "student.h"

namespace Ui {
class courseRegistration;
}

class courseRegistration : public QDialog
{
    Q_OBJECT

public:
    explicit courseRegistration(QWidget *parent = nullptr , MainWindow * m = nullptr,student* s=nullptr);
    void paintEvent(QPaintEvent *event) override;
    ~courseRegistration();

private slots:
    void on_Back_clicked();


    void on_RegisterButton_clicked();

private:
    Ui::courseRegistration *ui;
    MainWindow * mainWin;
    student* cur_student;
};

#endif // COURSEREGISTRATION_H
