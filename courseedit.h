#ifndef COURSEEDIT_H
#define COURSEEDIT_H

#include <QDialog>
#include "course.h"
#include "mainwindow.h"
namespace Ui {
class courseEdit;
}

class courseEdit : public QDialog
{
    Q_OBJECT

public:
    explicit courseEdit(course* c, MainWindow* m, QWidget *parent = nullptr);
    void paintEvent(QPaintEvent *event) override;
    ~courseEdit();

private slots:
    void on_editCoursePushButton_clicked();

    void on_backPushButton_clicked();

private:
    Ui::courseEdit *ui;
    course* edited_course;
    MainWindow* mainWin;
    void fillTeacherCombobox();
    void fillOldData();
    vector <teacher*> teachers_vector;
};

#endif // COURSEEDIT_H
