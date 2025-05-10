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
    ~courseManagement();

private:
    Ui::courseManagement *ui;
    MainWindow* mainWin;
    int curRowNum;
    void enterNewRow(course* c, int rowNum);
};

#endif // COURSEMANAGEMENT_H
