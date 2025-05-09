#ifndef COURSEMANAGEMENT_H
#define COURSEMANAGEMENT_H

#include <QDialog>

namespace Ui {
class courseManagement;
}

class courseManagement : public QDialog
{
    Q_OBJECT

public:
    explicit courseManagement(QWidget *parent = nullptr);
    ~courseManagement();

private:
    Ui::courseManagement *ui;
};

#endif // COURSEMANAGEMENT_H
