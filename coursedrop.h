#ifndef COURSEDROP_H
#define COURSEDROP_H

#include <QDialog>
#include "mainwindow.h"
#include "student.h"

namespace Ui {
class coursedrop;
}

class coursedrop : public QDialog
{
    Q_OBJECT

public:
    explicit coursedrop(MainWindow* m, student *s, QWidget *parent = nullptr);
    void paintEvent(QPaintEvent *event) override;
    ~coursedrop();

private slots:
    void on_Drop_clicked();

    void on_Back_clicked();

private:
    Ui::coursedrop *ui;
    student* cur_student;
    MainWindow* mainWin;
};

#endif // COURSEDROP_H
