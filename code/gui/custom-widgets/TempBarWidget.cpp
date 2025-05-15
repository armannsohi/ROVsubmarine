#include "TempBarWidget.h"
#include <QPainter>
#include <QLinearGradient>
#include <QPen>
#include <QFontMetrics>

TemperatureBar::TemperatureBar(QWidget* parent) : QWidget(parent){
    setMinimumSize(40, 150);
    setMaximumWidth(60);
}

void TemperatureBar::set_temperature(double temp)
{
    if (temp < 0) this->temp = 0;
    if (temp > 50) this->temp = 50;
    if (this->temp != temp) {
        this->temp = temp;
        update(); 
    }
}

void TemperatureBar::paintEvent(QPaintEvent*){
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    const int bar_margin = 15;
    QRect bar_rect(bar_margin, 10, width()-2*bar_margin, height()-30);

    painter.setPen(QPen(Qt::black, 2));
    painter.drawRect(bar_rect);

   
    QLinearGradient grad(bar_rect.bottomLeft(), bar_rect.topLeft()); //gradient
    grad.setColorAt(0.0, Qt::blue);   
    grad.setColorAt(1.0, Qt::red);   
    painter.setPen(Qt::NoPen);
    painter.setBrush(grad);
    painter.drawRect(bar_rect);

    // Draw fill up to current temperature
    double percent = this->temp / 50.0;
    int fill_height = int(bar_rect.height() * percent);
    QRect fill_rect(bar_rect.left(), bar_rect.bottom()-fill_height, bar_rect.width(), fill_height);

    // Gradient for fill: same as above, but clipped to fill_rect
    QLinearGradient fill_grad(fill_rect.bottomLeft(), fill_rect.topLeft());
    fill_grad.setColorAt(0.0, Qt::blue);
    fill_grad.setColorAt(1.0, Qt::red);
    painter.setBrush(fill_grad);
    painter.drawRect(fill_rect);

    // Draw temperature label
    painter.setPen(Qt::black);
    QString label = QString("%1 °C").arg(int(this->temp));
    QFontMetrics fm(font());
    int textWidth = fm.horizontalAdvance(label);
    painter.drawText(width()/2 - textWidth/2, height()-8, label);
}
