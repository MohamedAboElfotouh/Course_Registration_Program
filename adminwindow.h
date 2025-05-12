#ifndef ADMINWINDOW_H
#define ADMINWINDOW_H
#include <QPainter>
#include <QDialog>
#include "user.h"
#include "mainwindow.h"
namespace Ui {
class adminwindow;
}

class adminwindow : public QDialog
{
    Q_OBJECT

public:
    explicit adminwindow(MainWindow* m, QWidget *parent = nullptr);
    ~adminwindow();
   void paintEvent(QPaintEvent *event) override;
private slots:
    void on_backPushButton_clicked();

    void on_Register_clicked();

    void on_createCourseBackPushButton_clicked();

    void on_manageCoursesBackPushButton_clicked();

    void on_deleteUserPushButton_clicked();

private:
    Ui::adminwindow *ui;
    bool validateData(QString username, QString password);
    int curRowNum;
    void enterNewRow(user* u, int rowNum);
    MainWindow* mainWin;
    bool isValidUsername(const QString& username);
    bool isValidPassword(const QString& password);
    bool isValidName(const QString& name);
};

#endif // ADMINWINDOW_H
