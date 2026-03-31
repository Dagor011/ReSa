// temperature.h

#ifndef TEMPERATURE_H
#define TEMPERATURE_H

#include <QObject>

class Temperature : public QObject
{
    Q_OBJECT

public:
    static double getCpuTemperature();
};

#endif // TEMPERATURE_H
