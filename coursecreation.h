#ifndef COURSECREATION_H
#define COURSECREATION_H

#include <QDialog>

namespace Ui {
class courseCreation;
}

class courseCreation : public QDialog
{
    Q_OBJECT

public:
    explicit courseCreation(QWidget *parent = nullptr);
    ~courseCreation();

private slots:
    void on_Back_clicked();

private:
    Ui::courseCreation *ui;
};

#endif // COURSECREATION_H
