#include "widget.h"
#include "ui_widget.h"
#include "cpuload.h"
#include "temperature.h"
#include <QTimer>
#include <QPainter>
#include <QtMinMax>
#include <QMouseEvent>
#include "settings_dialog.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QProcess>
#include <QLabel>
#include <iostream>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    // === СОЗДАЁМ КНОПКУ НАСТРОЕК ===
    QPushButton *settingsButton = new QPushButton(this);
    settingsButton->setIcon(QIcon(":/free-icon-letter-z-7448244.png"));
    settingsButton->setFlat(true);
    settingsButton->setToolTip("Настройки");
    settingsButton->setFixedSize(32, 32);

    // === РАСПОЛАГАЕМ КНОПКУ В ПРАВОМ ВЕРХНЕМ УГЛУ ===
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(settingsButton, 0, Qt::AlignRight | Qt::AlignTop);
    layout->setContentsMargins(0, 0, 2, 0);

    // === СВЯЗЫВАЕМ КНОПКУ С ОКНОМ НАСТРОЕК ===
    connect(settingsButton, &QPushButton::clicked, this, [this]() {
        SettingsDialog dialog(this);
        dialog.exec();
    });

    // === НАСТРОЙКА ПРОЗРАЧНОСТИ ===
    setAttribute(Qt::WA_TranslucentBackground);
    setAutoFillBackground(false);

    // === ЗАГРУЗКА РАБОЧЕГО СТОЛА ===
    HWND desktopWnd = GetDesktopWindow();
    HWND hwnd = reinterpret_cast<HWND>(winId());
    SetParent(hwnd, desktopWnd);

    setWindowFlags(
        Qt::Tool
        | Qt::FramelessWindowHint
        | Qt::WindowDoesNotAcceptFocus
        | Qt::WindowStaysOnBottomHint
        | Qt::X11BypassWindowManagerHint
        );
    resize(400, 200);

    infoLabel = new QLabel(this);
    infoLabel->setAlignment(Qt::AlignCenter);
    infoLabel->setStyleSheet("background-color: rgba(0, 0, 0, 180); color: white;");
    infoLabel->setMinimumHeight(30);

    loadLabel = new QLabel(this);
    loadLabel->setAlignment(Qt::AlignCenter);
    loadLabel->setStyleSheet("background-color: rgba(0, 0, 0, 180); color: white;");
    loadLabel->setMinimumHeight(30);

    int labelWidth = 200;
    int labelHeight = 30;
    int margin = 5;

    int xPos1 = margin;
    int yPos = height() - labelHeight - margin;
    infoLabel->setGeometry(xPos1, yPos, labelWidth, labelHeight);
    int xPos2 = xPos1 + labelWidth + margin;
    loadLabel->setGeometry(xPos2, yPos, labelWidth, labelHeight);

    // СОЕДИНЯЕМ СЛОТ ОБНОВЛЕНИЯ ЧАСТОТЫ
    connect(&freqMonitor, &CpuFrequencyMonitor::frequencyUpdated, this, &Widget::onFrequencyUpdated);

    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Widget::updateData);
    timer->start(1000);
}

Widget::~Widget()
{
    delete ui;
}

void Widget::updateData() {
    CpuLoad currentLoad = GetLoad();
    double loadPercent = calculate(prevLoad, currentLoad);

    history.push_back(loadPercent);
    if (history.size() > 100) history.erase(history.begin());

    prevLoad = currentLoad;
      loadLabel->setText(QString("CPU Load: %1 %").arg(QString::number(loadPercent, 'f', 2)));
    update(); // Перерисовка виджета

}

void Widget::onFrequencyUpdated(double frequency) {
    currentCpuFrequency = frequency;
    infoLabel->setText(QString("Current CPU Freq: %1 MHz").arg(QString::number(frequency, 'f', 2)));
}





void Widget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        mousePressed = true;
        dragPosition = event->globalPosition().toPoint() - frameGeometry().topLeft();
        event->accept();
    }
}

void Widget::mouseMoveEvent(QMouseEvent *event)
{
    if (mousePressed && (event->buttons() & Qt::LeftButton)) {
        move(event->globalPosition().toPoint() - dragPosition);
        event->accept();
    }
}


void Widget::mouseReleaseEvent(QMouseEvent *event)
{
    mousePressed = false;
    event->accept();
}

