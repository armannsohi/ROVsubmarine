#pragma once

#include<QFile>
#include<QTextStream>
#include<QApplication>
#include<QWidget>

class StylesheetLoader {
    public:
        static void load_stylesheet(QApplication &app, const QString &file_name);
        static void load_stylesheet(QWidget &widget, const QString &file_name);
};