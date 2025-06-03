#pragma once

#include <QWidget>

class CompassWidget : public QWidget {
    Q_OBJECT
public:
    explicit CompassWidget(QWidget* parent = nullptr);

    void setDegrees(double degrees);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    double degrees = 0.0; // 0-360 degrees, 0 = North
};
