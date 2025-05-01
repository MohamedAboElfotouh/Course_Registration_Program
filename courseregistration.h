#ifndef COURSEREGISTRATION_H
#define COURSEREGISTRATION_H

#include <QWidget>

namespace Ui {
class CourseRegistration;
}

class CourseRegistration : public QWidget
{
    Q_OBJECT

public:
    explicit CourseRegistration(QWidget *parent = nullptr);
    ~CourseRegistration();

private:
    Ui::CourseRegistration *ui;
};

#endif // COURSEREGISTRATION_H
