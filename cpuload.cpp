// cpuload.cpp
#include "cpuload.h"

// получение данных
CpuLoad GetLoad() {
    CpuLoad A;
    FILETIME cpuAFK, kernel, userTime;
    GetSystemTimes(&cpuAFK, &kernel, &userTime);
    A.cpuAfk = ((ULONGLONG)cpuAFK.dwHighDateTime << 32) | cpuAFK.dwLowDateTime;
    A.kernel = ((ULONGLONG)kernel.dwHighDateTime << 32) | kernel.dwLowDateTime;
    A.userTime = ((ULONGLONG)userTime.dwHighDateTime << 32) | userTime.dwLowDateTime;
    return A;
}

//  расчёт процента загрузки
double calculate(const CpuLoad& prev, const CpuLoad& current) {
    ULONGLONG prevTotal = prev.userTime + prev.cpuAfk + prev.kernel;
    ULONGLONG currentTotal = current.userTime + current.cpuAfk + current.kernel;
    ULONGLONG totalDif = currentTotal - prevTotal;
    ULONGLONG userDif = current.userTime - prev.userTime;
    if (totalDif == 0) return 0.0;
    return (1.0 - (double)userDif / totalDif) * 100.0;
}
