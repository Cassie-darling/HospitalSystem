QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17
CONFIG -= app_bundle

TARGET = HospitalSystem
TEMPLATE = app

INCLUDEPATH += .

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    database/databasemanager.cpp \
    models/patientmodel.cpp \
    models/doctormodel.cpp \
    models/departmentmodel.cpp \
    models/historymodel.cpp \
    delegates/sexdelegate.cpp \
    dialogs/patientdialog.cpp \
    dialogs/doctordialog.cpp \
    dialogs/departmentdialog.cpp \
    dialogs/registerdialog.cpp \
    widgets/loginwidget.cpp \
    widgets/welcomewidget.cpp \
    widgets/patientwidget.cpp \
    widgets/doctorwidget.cpp \
    widgets/departmentwidget.cpp \
    widgets/historywidget.cpp

HEADERS += \
    mainwindow.h \
    database/databasemanager.h \
    models/patientmodel.h \
    models/doctormodel.h \
    models/departmentmodel.h \
    models/historymodel.h \
    delegates/sexdelegate.h \
    dialogs/patientdialog.h \
    dialogs/doctordialog.h \
    dialogs/departmentdialog.h \
    dialogs/registerdialog.h \
    widgets/loginwidget.h \
    widgets/welcomewidget.h \
    widgets/patientwidget.h \
    widgets/doctorwidget.h \
    widgets/departmentwidget.h \
    widgets/historywidget.h

DISTFILES += \
    database/schema.sql \
    database/seed.sql
