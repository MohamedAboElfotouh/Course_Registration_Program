#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "student.h"
#include "teacher.h"
#include "user.h"
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void addUser(user* u);
    user* findUser(const QString& username);
    int nxt_id = 2;
    user admin;
    int getUserNum();
    user* getUser(int idx);
    void saveUsersToFile();
    void loadUsersFromFile();

private slots:
    void on_loginPushButton_clicked();

private:
    Ui::MainWindow *ui;
    vector <user*> registeredUsers;

};
#endif // MAINWINDOW_H
