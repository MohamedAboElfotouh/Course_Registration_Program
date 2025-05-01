#ifndef COURSEREGISTRATION_H
#define COURSEREGISTRATION_H

#include <QDialog>

namespace Ui {
class courseRegistration;
}

class courseRegistration : public QDialog
{
    Q_OBJECT

public:
    explicit courseRegistration(QWidget *parent = nullptr);
    ~courseRegistration();

private slots:
    void on_Back_clicked();

private:
    Ui::courseRegistration *ui;
};

#endif // COURSEREGISTRATION_H
