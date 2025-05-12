#ifndef COURSEDROP_H
#define COURSEDROP_H

#include <QDialog>

namespace Ui {
class coursedrop;
}

class coursedrop : public QDialog
{
    Q_OBJECT

public:
    explicit coursedrop(QWidget *parent = nullptr);
    ~coursedrop();

private:
    Ui::coursedrop *ui;
};

#endif // COURSEDROP_H
