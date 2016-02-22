#-------------------------------------------------
#
# Project created by QtCreator 2015-06-05T10:25:39
#
#-------------------------------------------------

QT       += core gui sql printsupport network

CONFIG(debug,debug|release) {
        DESTDIR = ../QtAdminBuild/debug
}else{
        DESTDIR = ../QtAdminBuild/release
}


greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = QtAdmin
TEMPLATE = app

# QMAKE_CXXFLAGS += -j 4

SOURCES += main.cpp\
        mainwindow.cpp \
    dialoglogin.cpp \
    tools/common.cpp \
    tools/commongui.cpp \
    tools/csv.cpp \
    tools/dialogwait.cpp \
    tools/sql.cpp \
    tools/suggestbox.cpp \
    tools/barcode.cpp \
    tools/qftp.cpp \
    tools/qurlinfo.cpp \
    sqltools.cpp \
    mainwindow_tabcongif.cpp \
    mainwindow_tabadmin.cpp \
    suggest.cpp \
    highlighter.cpp \
    tools/timespan.cpp \
    dialogprint.cpp \
    simulation.cpp \
    tools/qcustomplot.cpp \
    mainwindow_tabmanager.cpp \
    dialogprogress.cpp \
    plot.cpp \
    statistics.cpp \
    mainwindow_tabchat.cpp \
    dialogcreatekiosk.cpp

HEADERS  += mainwindow.h \
    dialoglogin.h \
    tools/common.h \
    tools/commongui.h \
    tools/csv.h \
    tools/dialogwait.h \
    tools/sql.h \
    tools/suggestbox.h \
    globals.h \
    tools/barcode.h \
    tools/qftp.h \
    tools/qurlinfo.h \
    sqltools.h \
    suggest.h \
    highlighter.h \
    tools/timespan.h \
    dialogprint.h \
    simulation.h \
    tools/qcustomplot.h \
    dialogprogress.h \
    plot.h \
    statistics.h \
    dialogcreatekiosk.h

FORMS    += mainwindow.ui \
    dialoglogin.ui \
    tools/dialogwait.ui \
    dialogprint.ui \
    dialogprogress.ui \
    dialogcreatekiosk.ui

DISTFILES += \
    etc/settings.ini \
    etc/images/icon.png \
    etc/db/fill.sql \
    etc/db/init.sql \
    trash.txt \
    etc/db/keywords.txt

RESOURCES += \
    resource.qrc
