#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QDialog>
#include "mainwindow.h"

namespace Ui {
class dashboard;
}

class dashboard : public QDialog
{
    Q_OBJECT

public:
    explicit dashboard(user *u=nullptr, QWidget *parent = nullptr,MainWindow *mainWin=nullptr);
      void paintEvent(QPaintEvent *event) override;
    ~dashboard();
      void updateCourseInstructorTable();
private slots:
    void on_Back_clicked();

    void on_RegisterOrDrop_clicked();

    void on_Drop_clicked();

    void on_pushButton_clicked();

    void on_reportsPush_clicked();

private:
    Ui::dashboard *ui;
    MainWindow *mainWin;
    user *u;
};

#endif // DASHBOARD_H
