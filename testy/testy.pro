# Testy okna w obu językach: qmake testy/testy.pro && make && ./testy
QT += core gui widgets testlib
CONFIG += c++11 lrelease embed_translations
TARGET = testy
INCLUDEPATH += ..

SOURCES += test_jezyki.cpp ../konwerter.cpp ../studio.cpp
HEADERS += ../konwerter.h ../studio.h
FORMS += ../konwerter.ui
TRANSLATIONS += ../tlumaczenia/konwerter_en.ts
