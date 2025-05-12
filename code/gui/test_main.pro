QT += widgets

CONFIG += c++17

SOURCES += test_main.cpp custom-widgets/ReactiveLabel.cpp custom-widgets/StylesheetUtils.cpp

HEADERS += custom-widgets/ReactiveLabel.h custom-widgets/StylesheetUtils.h

INCLUDEPATH += custom-widgets

RESOURCES += resources/resources.qrc