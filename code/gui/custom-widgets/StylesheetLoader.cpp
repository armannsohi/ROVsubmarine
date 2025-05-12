#include "StylesheetLoader.h"

void StylesheetLoader::load_stylesheet(QApplication &app, const QString &file_name){

    QFile file(file_name);

    if(file.open(QFile::ReadOnly | QFile::Text)) {

        // QSS File to QString
        QTextStream fstream = QTextStream(&file);
        QString stylesheet_str = fstream.readAll();

        app.setStyleSheet(stylesheet_str);
    }
}

void StylesheetLoader::load_stylesheet(QWidget &widget, const QString &file_name){

    QFile file(file_name);

    if(file.open(QFile::ReadOnly | QFile::Text)) {
        
        // QSS File to QString
        QTextStream fstream = QTextStream(&file);
        QString stylesheet_str = fstream.readAll();

        widget.setStyleSheet(stylesheet_str);
    }
}
