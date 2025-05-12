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
    explicit coursedrop(QWidget *parent = nullptr,MainWindow* m=nullptr,student *s=nullptr);
    ~coursedrop();

private:
    Ui::coursedrop *ui;
};

#endif // COURSEDROP_H
