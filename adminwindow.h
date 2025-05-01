#ifndef ADMINWINDOW_H
#define ADMINWINDOW_H

#include <QDialog>
#include "user.h"
namespace Ui {
class adminWindow;
}

class adminWindow : public QDialog
{
    Q_OBJECT

public:
    explicit adminWindow(QWidget *parent = nullptr);
    ~adminWindow();

private slots:
    void on_backPushButton_clicked();

    void on_registerStudentPushButton_clicked();

    void on_registerTeacherPushButton_clicked();

    void on_createCourseBackPushButton_clicked();

private:
    Ui::adminWindow *ui;
    bool validateData(QString username, QString password);
    int curRowNum;
    void enterNewRow(user* u, int rowNum);
};

#endif // ADMINWINDOW_H
