#ifndef REPORTS_H
#define REPORTS_H

#include <QDialog>
#include "mainwindow.h"

namespace Ui {
class reports;
}

class reports : public QDialog
{
    Q_OBJECT

public:
    explicit reports(QWidget *parent = nullptr,user* u=nullptr,MainWindow*m=nullptr);
    ~reports();
  void paintEvent(QPaintEvent *event) override;
    void updatereportstable();
  private slots:
  void on_exportButton_clicked();

      void on_backReport_clicked();

  private:
    Ui::reports *ui;
    user* u;
      MainWindow *mainWin;
};

#endif // REPORTS_H
