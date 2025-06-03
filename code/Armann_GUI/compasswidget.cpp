#include "compasswidget.h"
#include <QPainter>
#include <QPen>
#include <QFontMetrics>
#include <QtMath>

CompassWidget::CompassWidget(QWidget* parent)
    : QWidget(parent)
{
    setMinimumSize(100, 100);
}

void CompassWidget::setDegrees(double deg)
{
    deg = fmod(deg, 360.0);
    if (deg < 0) deg += 360.0;

    if (degrees != deg) {
        degrees = deg;
        update();
    }
}

void CompassWidget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int w = width();
    int h = height();
    int radius = qMin(w, h) / 2 - 10;
    QPoint center(w / 2, h / 2);

    // Draw outer circle
    painter.setPen(QPen(Qt::black, 2));
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(center, radius, radius);

    // Draw N, E, S, W labels
    QFont font = painter.font();
    font.setBold(true);
    painter.setFont(font);

    const QStringList directions = {"N", "E", "S", "W"};
    const QPoint offsets[] = {
        QPoint(0, -radius + 15),
        QPoint(radius - 15, 0),
        QPoint(0, radius - 5),
        QPoint(-radius + 10, 0)
    };

    for (int i = 0; i < 4; ++i) {
        QString text = directions[i];
        QFontMetrics fm(font);
        int textWidth = fm.horizontalAdvance(text);
        int ascent = fm.ascent();

        QPoint pos = center + offsets[i];

        switch(i) {
        case 0: // N (top)
            pos.rx() -= textWidth / 2;
            pos.ry() += ascent / 2;  // push baseline down a bit
            break;
        case 1: // E (right)
            pos.ry() += ascent / 2;  // vertically center
            break;
        case 2: // S (bottom)
            pos.rx() -= textWidth / 2;
            pos.ry() -= fm.descent(); // raise baseline up slightly, so text sits inside circle
            break;
        case 3: // W (left)
            pos.rx() -= 2.5;             // push right a bit so not too far left
            pos.ry() += ascent / 2;   // vertically center
            break;
        }

        painter.drawText(pos, text);
    }




    // Draw arrow pointing to degrees
    painter.setPen(QPen(Qt::red, 3));
    painter.setBrush(Qt::red);

    // Arrow line length
    int arrowLength = radius - 20;

    // Convert degrees to radians and calculate arrow endpoint
    double angleRad = qDegreesToRadians(degrees - 90.0); // Subtract 90 to make 0 = North (up)
    QPoint arrowEnd(center.x() + int(arrowLength * cos(angleRad)),
                    center.y() + int(arrowLength * sin(angleRad)));

    painter.drawLine(center, arrowEnd);

    // Draw arrowhead as a triangle
    double arrowSize = 10.0;
    QPointF arrowHeadPoints[3];
    double angleLeft = angleRad + M_PI / 8;
    double angleRight = angleRad - M_PI / 8;

    arrowHeadPoints[0] = arrowEnd;
    arrowHeadPoints[1] = QPointF(arrowEnd.x() - arrowSize * cos(angleLeft),
                                 arrowEnd.y() - arrowSize * sin(angleLeft));
    arrowHeadPoints[2] = QPointF(arrowEnd.x() - arrowSize * cos(angleRight),
                                 arrowEnd.y() - arrowSize * sin(angleRight));

    painter.drawPolygon(arrowHeadPoints, 3);
}
