#include "coursedrop.h"
#include "ui_coursedrop.h"

coursedrop::coursedrop(MainWindow* m,student* s, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::coursedrop)
{
    ui->setupUi(this);
}

coursedrop::~coursedrop()
{
    delete ui;
}
