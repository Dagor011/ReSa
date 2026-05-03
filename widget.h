#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QLabel>
#include <QTimer>
#include <QVector>
#include <windows.h>
#include "cpuload.h"
#include "temperature.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private slots:
    void updateData();
 void onFrequencyUpdated(double frequency);

private:
    Ui::Widget *ui;
    CpuLoad prevLoad;
    std::vector<double> history;

    bool mousePressed = false; // Флаг нажатия мыши
    QPoint dragPosition;       // Начальная позиция мыши

    QString lineColor = "#00FFFF"; // Начальный цвет линии
    bool showTemperature = true;

    QLabel* infoLabel;
    QLabel* loadLabel;
    // Экземпляр класса для получения частоты CPU
    CpuFrequencyMonitor freqMonitor;
      double currentCpuFrequency;

};
#endif // WIDGET_H
