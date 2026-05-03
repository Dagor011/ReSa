#include "temperature.h"
#include <QCoreApplication>
#include <QThread>
#include <QElapsedTimer>
#include <iostream>

    // Вспомогательная функция для чтения счётчика тактов
    static inline uint64_t rdtsc() {
    unsigned int lo, hi;
    asm volatile("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

CpuFrequencyMonitor::CpuFrequencyMonitor(QObject *parent)
    : QObject(parent)
    , currentFrequency(0.0)
{
    // Перемещаем себя в отдельный поток для непрерывного мониторинга
    moveToThread(&workerThread);

    // Соединяем сигнал потока с нашим слотом
    connect(&workerThread, &QThread::started, this, &CpuFrequencyMonitor::measureFrequency);

    // Запускаем поток
    workerThread.start();
}

CpuFrequencyMonitor::~CpuFrequencyMonitor() {
    // Останавливаем поток
    workerThread.quit();
    workerThread.wait();
}

double CpuFrequencyMonitor::getCurrentFrequency() const {
    return currentFrequency;
}

void CpuFrequencyMonitor::internalMeasureFrequency() {
    uint64_t start, end;
    const int intervalMs = 100;

    start = rdtsc();

    // Небольшая дополнительная нагрузка
    for (size_t i = 0; i < 10000000; ++i) {
        volatile size_t dummy = i * i;
    }

    QElapsedTimer timer;
    timer.start();
    while (timer.elapsed() < intervalMs) {}

    end = rdtsc();

    uint64_t cycles = end - start;
    double freq_ghz = static_cast<double>(cycles) / 1e6 / (intervalMs / 1000.0);

    emit frequencyUpdated(freq_ghz);
}

void CpuFrequencyMonitor::measureFrequency() {
    while (true) {
        internalMeasureFrequency();
        QThread::msleep(100); // Спим 100 мс между замерами
    }
}
