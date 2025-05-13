#include "ReactiveLabel.h"

ReactiveLabel::ReactiveLabel(const QString &text, QWidget *parent)
: QLabel(text,parent), default_text(text) {
    StylesheetLoader::load_stylesheet(*this,":/main_styles.qss");
    setAlignment(Qt::AlignCenter);
    setFocusPolicy(Qt::StrongFocus);
}

void ReactiveLabel::keyPressEvent(QKeyEvent *event){
    if(event->key()==Qt::Key_Space) this->setText("Pressed SPACE");
    QLabel::keyPressEvent(event);
}

void ReactiveLabel::keyReleaseEvent(QKeyEvent *event){
    if(event->key()==Qt::Key_Space) this->setText(default_text);
    QLabel::keyReleaseEvent(event);
}
