#pragma once
#include<QLabel>
#include<QKeyEvent>
#include<QApplication>
#include "StylesheetUtils.h"

class ReactiveLabel : public QLabel {
    Q_OBJECT

public:
    ReactiveLabel(const QString &text, QWidget* parent = nullptr);
    
protected:
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;

private:
    QString default_text;
};