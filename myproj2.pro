QT       += core gui
QT += multimedia
CONFIG += resources_big

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Enemy.cpp \
    Map.cpp \
    MapItem.cpp \
    ShopWindow.cpp \
    UpgradeDialog.cpp \
    beam.cpp \
    character.cpp \
    global.cpp \
    main.cpp \
    mainwindow.cpp \
    pausedialog.cpp \
    selectCharacter.cpp \
    startWindow.cpp

HEADERS += \
    Enemy.h \
    Map.h \
    MapItem.h \
    ShopWindow.h \
    UpgradeDialog.h \
    beam.h \
    character.h \
    global.h \
    mainwindow.h \
    pausedialog.h \
    selectCharacter.h \
    startWindow.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc
