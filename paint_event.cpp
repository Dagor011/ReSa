// paint_event.cpp

#include "widget.h"
#include <QPainter>

void Widget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    if (history.empty()) return;

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    int width = this->width();
    int height = this->height();



    painter.fillRect(rect(), QColor(0, 0, 0, 204));

    painter.setPen(QColor(lineColor));

    // Берем последние 100 точек
    int visiblePoints = qMin(history.size(), size_t(100));
    int firstIndex = history.size() - visiblePoints;

    // Первая точка
    int x1 = 0;

    int y1 = static_cast<int>(history[firstIndex] * height / 100);

    //линии между точками
    for (int i = firstIndex + 1; i < history.size(); ++i) {
        int x2 = (i - firstIndex) * width / (visiblePoints - 1);

        int y2 = static_cast<int>(history[i] * height / 100);
        painter.drawLine(x1, y1, x2, y2);
        x1 = x2;
        y1 = y2;
    }
//if (showTemperature && cachedTemperature != -1.0)

    painter.setPen(Qt::lightGray);
    painter.drawLine(0, 0, width, 0);       // Верхняя граница (100%)
    painter.drawLine(0, height, width, height); // Нижняя граница (0%)
}
