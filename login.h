#ifndef LOGIN_H
#define LOGIN_H
#include "mainwindow.h"
#include <QDialog>

namespace Ui {
class login;
}

class login : public QDialog
{
    Q_OBJECT

public:
    explicit login(MainWindow* m, QWidget *parent = nullptr);
    ~login();
void paintEvent(QPaintEvent *event) override;
private slots:
    void on_backPushButton_clicked();

    void on_loginPushButton_clicked();

private:
    Ui::login *ui;
    MainWindow* mainWin;
};

#endif // LOGIN_H
