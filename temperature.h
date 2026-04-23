#ifndef TEMPERATURE_H
#define TEMPERATURE_H

#include <optional>
#include <comdef.h>
#include <Wbemidl.h>

class TemperatureMonitor {
public:
    TemperatureMonitor();
    ~TemperatureMonitor();

    // Запрещаем копирование, так как класс владеет ресурсами
    TemperatureMonitor(const TemperatureMonitor&) = delete;
    TemperatureMonitor& operator=(const TemperatureMonitor&) = delete;

    // Функция для получения температуры
    // Возвращает std::optional, чтобы отличить "0 градусов" от "ошибки получения данных"
    std::optional<double> getCpuTemperature();

private:
    bool isInitialized;
    IWbemLocator* pWmiLocator;
    IWbemServices* pWmiServices;
};

#endif // TEMPERATURE_H
