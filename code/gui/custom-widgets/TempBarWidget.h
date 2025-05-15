#pragma once

#include <QWidget>

class TemperatureBar : public QWidget{
    Q_OBJECT
public:

    TemperatureBar(QWidget* parent = nullptr);
    void set_temperature(double temp); 

protected:

    void paintEvent(QPaintEvent* event) override;

private:

    double temp = 0.0; 
};