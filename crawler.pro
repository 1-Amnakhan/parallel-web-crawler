QT       += core gui widgets

CONFIG   += c++17

TARGET   = crawler
TEMPLATE = app

SOURCES += \
    main.cpp \
    MainWindow.cpp \
    Crawler.cpp \
    URLQueue.cpp

HEADERS += \
    MainWindow.h \
    Crawler.h \
    URLQueue.h \
    VisitedSet.h \
    KeywordIndex.h \
    Stats.h \
    LogQueue.h \
    DummyWeb.h

FORMS += \
    MainWindow.ui

LIBS += -lpthread
