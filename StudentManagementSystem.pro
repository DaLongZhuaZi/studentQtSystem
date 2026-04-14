# StudentManagementSystem.pro
# Qt 学生管理系统项目配置文件

QT       += core widgets
CONFIG   += c++17 console
CONFIG   -= app_bundle

TARGET = StudentManagementSystem
TEMPLATE = app

SOURCES += \
    main.cpp \
    Student.cpp \
    StudentManager.cpp \
    MainWindow.cpp

HEADERS += \
    Student.h \
    StudentManager.h \
    MainWindow.h