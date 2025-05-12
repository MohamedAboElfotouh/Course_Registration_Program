#include "coursedrop.h"
#include "ui_coursedrop.h"

coursedrop::coursedrop(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::coursedrop)
{
    ui->setupUi(this);
}

coursedrop::~coursedrop()
{
    delete ui;
}
