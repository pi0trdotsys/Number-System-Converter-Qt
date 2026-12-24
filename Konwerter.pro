QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    konwerter.cpp \
    studio.cpp

HEADERS += \
    konwerter.h \
    studio.h

FORMS += \
    konwerter.ui

# Napisy w kodzie są po polsku. lrelease (z Qt Linguist) dołącza angielskie do programu.
TRANSLATIONS += tlumaczenia/konwerter_en.ts
CONFIG += lrelease embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES +=
