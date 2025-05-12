QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    adminwindow.cpp \
    course.cpp \
    coursecreation.cpp \
    coursedrop.cpp \
    courseedit.cpp \
    coursemanagement.cpp \
    courseregistration.cpp \
    dashboard.cpp \
    login.cpp \
    main.cpp \
    mainwindow.cpp \
    reports.cpp \
    schedule.cpp \
    student.cpp \
    teacher.cpp \
    user.cpp

HEADERS += \
    adminwindow.h \
    course.h \
    coursecreation.h \
    coursedrop.h \
    courseedit.h \
    coursemanagement.h \
    courseregistration.h \
    dashboard.h \
    login.h \
    mainwindow.h \
    reports.h \
    schedule.h \
    student.h \
    teacher.h \
    user.h

FORMS += \
    adminwindow.ui \
    coursecreation.ui \
    coursedrop.ui \
    courseedit.ui \
    coursemanagement.ui \
    courseregistration.ui \
    dashboard.ui \
    login.ui \
    mainwindow.ui \
    reports.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    Resources/Background_image.jpg

RESOURCES += \
    Assets.qrc
