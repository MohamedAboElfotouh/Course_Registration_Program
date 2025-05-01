#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QWidget>
#include <QString>

namespace Ui {
class Dashboard;
}

class Dashboard : public QWidget
{
    Q_OBJECT

public:
    explicit Dashboard(const QString &studentName, QWidget *parent = nullptr);
    ~Dashboard();

private:
    Ui::Dashboard *ui;
};

#endif // DASHBOARD_H
