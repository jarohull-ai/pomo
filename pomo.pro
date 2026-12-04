QT += core gui qml quick quickcontrols2 dbus sql

CONFIG += c++17 release
TARGET = pomo
TEMPLATE = app

HEADERS += \
    src/pomodoromodel.h \
    src/dashboardmodel.h \
    src/theme.h \
    src/translator.h

SOURCES += \
    src/main.cpp \
    src/pomodoromodel.cpp \
    src/dashboardmodel.cpp \
    src/theme.cpp \
    src/translator.cpp

RESOURCES += src/resources.qrc
