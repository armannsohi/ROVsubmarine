QT += widgets

CONFIG += c++17

SOURCES += test_main.cpp custom-widgets/ReactiveLabel.cpp custom-widgets/StylesheetLoader.cpp

HEADERS += custom-widgets/ReactiveLabel.h custom-widgets/StylesheetLoader.h

INCLUDEPATH += custom-widgets

RESOURCES += resources/resources.qrc