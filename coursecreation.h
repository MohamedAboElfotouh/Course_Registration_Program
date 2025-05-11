#ifndef COURSECREATION_H
#define COURSECREATION_H
#include "mainwindow.h"
#include <QDialog>

namespace Ui {
class courseCreation;
}

class courseCreation : public QDialog
{
    Q_OBJECT

public:
    explicit courseCreation(MainWindow* m, QWidget *parent = nullptr);
    void paintEvent(QPaintEvent *event) override;
    ~courseCreation();

private slots:

    void on_backPushButton_clicked();

    void on_createCoursePushButton_clicked();

private:
    Ui::courseCreation *ui;
    MainWindow* mainWin;
    void fillTeacherCombobox();
    vector <teacher*> teachers_vector;
};

#endif // COURSECREATION_H
