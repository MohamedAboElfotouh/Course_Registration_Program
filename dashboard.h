#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QDialog>

namespace Ui {
class dashboard;
}

class dashboard : public QDialog
{
    Q_OBJECT

public:
    explicit dashboard(QString firstName, QWidget *parent = nullptr);
      void paintEvent(QPaintEvent *event) override;
    ~dashboard();

private slots:
    void on_Back_clicked();

    void on_RegisterOrDrop_clicked();

private:
    Ui::dashboard *ui;
};

#endif // DASHBOARD_H
