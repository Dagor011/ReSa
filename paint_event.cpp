// paint_event.cpp

#include "widget.h"
#include <QPainter>

void Widget::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);

    if (history.empty()) return;

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Оставляем 40 пикселей снизу для меток
    int graphHeight = height() - 40;

    // Рисуем только верхнюю часть окна
    painter.fillRect(0, 0, width(), graphHeight, QColor(0, 0, 0, 204));

    // Устанавливаем ограничение для рисования графика
    painter.setClipRect(0, 0, width(), graphHeight); // Ключевое изменение!

    // Остальные операции остаются теми же
    painter.setPen(QColor(lineColor));

    // Берем последние 100 точек
    int visiblePoints = qMin(history.size(), size_t(100));
    int firstIndex = history.size() - visiblePoints;

    // Первая точка
    int x1 = width();  // Начинаем с правого края
    int y1 = static_cast<int>(history[firstIndex] * graphHeight / 100);

    // Линия между точками
    for (int i = firstIndex + 1; i < history.size(); ++i) {
        int x2 = width() - (i - firstIndex) * width() / (visiblePoints - 1);
        int y2 = static_cast<int>(history[i] * graphHeight / 100);
        painter.drawLine(x1, y1, x2, y2);
        x1 = x2;
        y1 = y2;
    }

    // Границы графика
    painter.setPen(Qt::lightGray);
    painter.drawLine(0, 0, width(), 0);       // Верхняя граница (100%)
    painter.drawLine(0, graphHeight, width(), graphHeight); // Нижняя граница (0%)





}
