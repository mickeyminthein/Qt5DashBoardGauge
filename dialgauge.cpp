#include "dialgauge.h"
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <cmath>

DialGauge::DialGauge(QWidget *parent)
    : QWidget(parent), m_value(0.0), m_minValue(0.0), m_maxValue(100.0)
{
    // Ensure square aspect ratio behavior
    setMinimumSize(200, 200);
}

void DialGauge::setValue(double value) {
    if (value < m_minValue) value = m_minValue;
    if (value > m_maxValue) value = m_maxValue;

    if (m_value != value) {
        m_value = value;
        emit valueChanged(m_value);
        update(); // Forces a re-paint of the widget
    }
}

void DialGauge::setRange(double min, double max) {
    if (min >= max) return;
    m_minValue = min;
    m_maxValue = max;
    setValue(m_value);
}

void DialGauge::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Establish scale boundaries based on container size
    int size = qMin(width(), height());
    painter.translate(width() / 2.0, height() / 2.0); // Center the painter coordinate system
    painter.scale(size / 200.0, size / 200.0);       // Normalize mapping system to a reference 200x200 canvas

    // 1. Draw Background Dial Face
    painter.setPen(QPen(Qt::darkGray, 4));
    painter.setBrush(QBrush(QColor(30, 30, 30)));
    painter.drawEllipse(-90, -90, 180, 180);

    // 2. Draw Gauge Scale Ticks & Legible Scale Numbers
    int totalTicks = 11; // 0 to 10 increments
    for (int i = 0; i < totalTicks; ++i) {
        painter.save();

        // Calculate incremental rotation mapping factor
        double progress = static_cast<double>(i) / (totalTicks - 1);
        double angle = m_startAngle + progress * (m_endAngle - m_startAngle);

        painter.rotate(angle);

        // Draw the white tick marks
        painter.setPen(QPen(Qt::white, 2));
        painter.drawLine(0, -85, 0, -75); // Drawing structural line at the top position

        // Render scale numbers (Rotated cleanly to match ticks)
        double displayVal = m_minValue + progress * (m_maxValue - m_minValue);
        painter.setPen(Qt::white);

        // Boost size and weight for readability
        QFont tickFont("Arial", 9, QFont::Bold);
        painter.setFont(tickFont);

        // Draw standard numbers matching the ticks
        painter.drawText(QRect(-15, -70, 30, 15), Qt::AlignCenter, QString::number(static_cast<int>(displayVal)));

        painter.restore();
    }

    // 3. Draw Rotating Pointer Needle
    painter.save();
    double currentProgress = (m_value - m_minValue) / (m_maxValue - m_minValue);
    double targetAngle = m_startAngle + currentProgress * (m_endAngle - m_startAngle);
    painter.rotate(targetAngle);

    static const QPointF needlePoints[3] = {
        QPointF(-4, 0),
        QPointF(4, 0),
        QPointF(0, -80)
    };

    painter.setPen(Qt::NoPen);
    painter.setBrush(QBrush(Qt::red));
    painter.drawConvexPolygon(needlePoints, 3);
    painter.restore();

    // 4. Center Cap Accent Circle
    painter.setPen(QPen(Qt::lightGray, 2));
    painter.setBrush(QBrush(Qt::black));
    painter.drawEllipse(-10, -10, 20, 20);

    // 5. NEW: Clear Digital Readout Display (Lower Center)
    painter.save();

    // Draw a small background rectangle panel for the digital text
    painter.setPen(QPen(QColor(60, 60, 60), 1));
    painter.setBrush(QBrush(QColor(15, 15, 15)));
    painter.drawRoundedRect(QRect(-35, 40, 70, 25), 4, 4);

    // Draw the actual dynamic numeric value text inside the panel
    painter.setPen(QColor(0, 255, 255)); // High contrast Cyan color (or use Qt::white)
    QFont digitalFont("Arial", 12, QFont::Bold);
    painter.setFont(digitalFont);

    // Formats value to 1 decimal place (e.g., "45.2"). Use 'g' or 'f'
    QString valueText = QString::number(m_value, 'f', 1);

    painter.drawText(QRect(-35, 40, 70, 25), Qt::AlignCenter, valueText);

    painter.restore();
}


// void DialGauge::paintEvent(QPaintEvent *event) {
//     Q_UNUSED(event);

//     QPainter painter(this);
//     painter.setRenderHint(QPainter::Antialiasing);

//     // Establish scale boundaries based on container size
//     int size = qMin(width(), height());
//     painter.translate(width() / 2.0, height() / 2.0); // Center the painter coordinate system
//     painter.scale(size / 200.0, size / 200.0);       // Normalize mapping system to a reference 200x200 canvas

//     // 1. Draw Background Dial Face
//     painter.setPen(QPen(Qt::darkGray, 4));
//     painter.setBrush(QBrush(QColor(30, 30, 30)));
//     painter.drawEllipse(-90, -90, 180, 180);

//     // 2. Draw Gauge Scale Ticks
//     int totalTicks = 11; // 0 to 10 increments
//     painter.setPen(QPen(Qt::white, 2));

//     for (int i = 0; i < totalTicks; ++i) {
//         painter.save();

//         // Calculate incremental rotation mapping factor
//         double progress = static_cast<double>(i) / (totalTicks - 1);
//         double angle = m_startAngle + progress * (m_endAngle - m_startAngle);

//         painter.rotate(angle);
//         painter.drawLine(0, -85, 0, -75); // Drawing structural line at the top position

//         // Render tick text values
//         double displayVal = m_minValue + progress * (m_maxValue - m_minValue);
//         painter.setFont(QFont("Arial", 8));
//         painter.drawText(QRect(-15, -70, 30, 15), Qt::AlignCenter, QString::number(static_cast<int>(displayVal)));

//         painter.restore();
//     }

//     // 3. Draw Rotating Pointer Needle
//     painter.save();

//     // Map current metric values linearly to angular span
//     double currentProgress = (m_value - m_minValue) / (m_maxValue - m_minValue);
//     double targetAngle = m_startAngle + currentProgress * (m_endAngle - m_startAngle);

//     painter.rotate(targetAngle);

//     // Construct the needle polygon shape
//     static const QPointF needlePoints[3] = {
//         QPointF(-4, 0),
//         QPointF(4, 0),
//         QPointF(0, -80)
//     };

//     painter.setPen(Qt::NoPen);
//     painter.setBrush(QBrush(Qt::red));
//     painter.drawConvexPolygon(needlePoints, 3);
//     painter.restore();

//     // 4. Center Cap Accent Circle
//     painter.setPen(QPen(Qt::lightGray, 2));
//     painter.setBrush(QBrush(Qt::black));
//     painter.drawEllipse(-10, -10, 20, 20);
// }
