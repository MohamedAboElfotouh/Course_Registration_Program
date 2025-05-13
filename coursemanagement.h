#ifndef COURSEMANAGEMENT_H
#define COURSEMANAGEMENT_H

#include <QDialog>
#include "mainwindow.h"
namespace Ui {
class courseManagement;
}

class courseManagement : public QDialog
{
    Q_OBJECT

public:
    explicit courseManagement(MainWindow* m, QWidget *parent = nullptr);
    void paintEvent(QPaintEvent *event) override;
    ~courseManagement();

private slots:
    void on_backPushButton_clicked();

    void on_deleteCoursePushButton_clicked();

    void on_editCoursePushButton_clicked();

private:
    Ui::courseManagement *ui;
    MainWindow* mainWin;
    int curRowNum;
    void enterNewRow(course* c, int rowNum);
    void filterTable(const QString &query);
};

#endif // COURSEMANAGEMENT_H
