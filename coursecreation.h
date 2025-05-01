#ifndef COURSECREATION_H
#define COURSECREATION_H

#include <QWidget>

namespace Ui {
class CourseCreation;
}

class CourseCreation : public QWidget
{
    Q_OBJECT

public:
    explicit CourseCreation(QWidget *parent = nullptr);
    ~CourseCreation();

private:
    Ui::CourseCreation *ui;
};

#endif // COURSECREATION_H
