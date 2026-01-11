QT += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# Nom de l'exécutable
TARGET = BiblioSys
TEMPLATE = app

# Fichiers sources
SOURCES += \
    database.cpp \
    main.cpp \
    mainwindow.cpp \
    adherent.cpp \
    livre.cpp \
    emprunt.cpp \
    bibliotheque.cpp

# Fichiers d'en-tête
HEADERS += \
    database.h \
    mainwindow.h \
    adherent.h \
    livre.h \
    emprunt.h \
    bibliotheque.h

# Options de compilation
QMAKE_CXXFLAGS += -std=c++11

# Installation
target.path = $$[QT_INSTALL_EXAMPLES]/bibliotheque
INSTALLS += target
