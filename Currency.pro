QT += core gui widgets network
CONFIG += c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = Currency
SOURCES += main.cpp mainwindow.cpp rateclient.cpp dataexchange.cpp
HEADERS += mainwindow.h rateclient.h dataexchange.h
