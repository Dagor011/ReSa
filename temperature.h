#ifndef TEMPERATURE_H
#define TEMPERATURE_H

#include <QObject>
#include <QThread>
#include <QVector>

class CpuFrequencyMonitor : public QObject
{
    Q_OBJECT

signals:
    void frequencyUpdated(double frequency); // Сигнал обновления частоты

public:
    explicit CpuFrequencyMonitor(QObject *parent = nullptr);
    virtual ~CpuFrequencyMonitor();

    double getCurrentFrequency() const;

private slots:
    void measureFrequency();

private:
    QThread workerThread;
    double currentFrequency;

    // Внутренняя рабочая функция для замера частоты
    void internalMeasureFrequency();
};
#endif // TEMPERATURE_H
