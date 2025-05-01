#include "dashboard.h"
#include "ui_dashboard.h"

Dashboard::Dashboard(const QString &studentName, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Dashboard)
{
    ui->setupUi(this);
    ui->welcomeLabel->setText("Welcome, " + studentName + "!");
}

Dashboard::~Dashboard()
{
    delete ui;
}
