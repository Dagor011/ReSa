#include "widget.h"
#include "ui_widget.h"
#include "cpuload.h"
#include"temperature.h"
#include <QTimer>
#include <QPainter>
#include <QtMinMax>
#include <QMouseEvent>
#include "settings_dialog.h"
#include <QPushButton>
#include <QVBoxLayout>
#include<QProcess>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    // === СОЗДАЁМ КНОПКУ НАСТРОЕК ===
    QPushButton *settingsButton = new QPushButton(this);
    settingsButton->setIcon(QIcon(":/free-icon-letter-z-7448244.png")); // Иконка из ресурсов
    settingsButton->setFlat(true); // Плоская кнопка без рамки
    settingsButton->setToolTip("Настройки"); // Подсказка
    settingsButton->setFixedSize(32, 32); // Размер кнопки

    // === РАСПОЛАГАЕМ КНОПКУ В ПРАВОМ ВЕРХНЕМ УГЛУ ===
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(settingsButton, 0, Qt::AlignRight | Qt::AlignTop);
    layout->setContentsMargins(0, 0, 2, 0); // Небольшой отступ справа

    // === СВЯЗЫВАЕМ КНОПКУ С ОКНОМ НАСТРОЕК ===
    connect(settingsButton, &QPushButton::clicked, this, [this]() {
        SettingsDialog dialog(this);
        dialog.exec();
    });


    // === НАСТРОЙКА ПРОЗРАЧНОСТИ ===
    setAttribute(Qt::WA_TranslucentBackground); // Полупрозрачный фон
    setAutoFillBackground(false);               // Отключаем авто-заливку

    // === ЗАГРУЗКА РАБОЧЕГО СТОЛА ===
    HWND desktopWnd = GetDesktopWindow(); // HWND рабочего стола

    // === АЛЬТЕРНАТИВНЫЙ СПОСОБ ПОЛУЧЕНИЯ HWND ===
    HWND hwnd = reinterpret_cast<HWND>(winId()); // Через WinAPI
    SetParent(hwnd, desktopWnd);                // Наше окно становится дочерним


    setWindowFlags(
        Qt::Tool                     // Не в панели задач
        | Qt::FramelessWindowHint   // Без рамки
        | Qt::WindowDoesNotAcceptFocus // Не перехватывает фокус
        | Qt::WindowStaysOnBottomHint // Всегда под остальными окнами
        | Qt::X11BypassWindowManagerHint // Байтпас менеджера окон (Windows тоже учитывает)
        );





    prevLoad=GetLoad();
    resize(400, 200);

    QTimer *timer = new QTimer(this);
    connect(timer,&QTimer::timeout, this, &Widget::updateData);
    timer->start(1000);


}

Widget::~Widget()
{
    delete ui;
}


void Widget::updateData(){

    CpuLoad currentLoad=GetLoad();

    double loadPercent = calculate(prevLoad,currentLoad);

    history.push_back(loadPercent);
    if(history.size() > 100) history.erase(history.begin());

    prevLoad= currentLoad;
    update();

}

// void Widget::updateFrequency() {
//     float freq = Frequency::getCpuFrequency();

//     // Обновляем текст метки
//     if (freq >= 0.0f) {
//         frequencyLabel->setText(QString("Freq: %.2f GHz").arg(freq));
//     } else {
//         frequencyLabel->setText("Freq: N/A");
//     }
// }

// void Widget::resizeEvent(QResizeEvent *event) {
//     Q_UNUSED(event);

//     // Пересчитываем положение метки при изменении размеров окна
//     frequencyLabel->setGeometry(10, height() - 40, 150, 30);
// }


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

