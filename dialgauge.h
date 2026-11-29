#ifndef DIALGAUGE_H
#define DIALGAUGE_H

#include <QWidget>

class DialGauge : public QWidget {
    Q_OBJECT

public:
    explicit DialGauge(QWidget *parent = nullptr);

    // Getters and Setters
    double value() const { return m_value; }
    double minimum() const { return m_minValue; }
    double maximum() const { return m_maxValue; }

public slots:
    void setValue(double value);
    void setRange(double min, double max);

signals:
    void valueChanged(double newValue);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    double m_value;
    double m_minValue;
    double m_maxValue;

    // Fixed configuration angles for the gauge layout
    const double m_startAngle = -135.0; // Left angle bounds
    const double m_endAngle = 135.0;   // Right angle bounds
};

#endif // DIALGAUGE_H

