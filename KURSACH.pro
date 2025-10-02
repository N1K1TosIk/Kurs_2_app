QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

SOURCES += \
    categorytree.cpp \
    deleteformSend.cpp \
    delformpack.cpp \
    findres.cpp \
    findsenders.cpp \
    hashtable.cpp \
    main.cpp \
    mainwindow.cpp \
    package.cpp \
    packagetree.cpp \
    sendersdialog.cpp

HEADERS += \
    categorytree.h \
    deleteformSend.h \
    delformpack.h \
    findres.h \
    findsenders.h \
    hashtable.h \
    linkedlist.h \
    mainwindow.h \
    package.h \
    packagetree.h \
    sendersdialog.h

FORMS += \
    deleteformSend.ui \
    delformpack.ui \
    findres.ui \
    findsenders.ui \
    mainwindow.ui \
    package.ui \
    sendersdialog.ui

win32:RC_FILE = ico.rc

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
