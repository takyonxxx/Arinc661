QT += core gui svg xml
QT += positioning location network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets quickwidgets

TARGET = AgataEditor
TEMPLATE = app

DEFINES += QT_DEPRECATED_WARNINGS

CONFIG += c++14

HEADERS += \
    main/clientinterface.h \
    main\mainwindow.h \
    main\serverinterface.h

SOURCES += \
    main/clientinterface.cpp \
    main\main.cpp \
    main\mainwindow.cpp \
    main\serverinterface.cpp

RESOURCES += \
    resources.qrc

include($$PWD/qtpropertybrowser/src/qtpropertybrowser.pri)
include($$PWD/a661_editor.pri)
include($$PWD/a661_manager.pri)

FORMS += \
    main/clientinterface.ui \
    main\serverinterface.ui



