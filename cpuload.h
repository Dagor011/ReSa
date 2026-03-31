// cpuload.h
#ifndef CPULOAD_H
#define CPULOAD_H

#include <windows.h>


struct CpuLoad {
    ULONGLONG cpuAfk;
    ULONGLONG kernel;
    ULONGLONG userTime;
};


CpuLoad GetLoad();


double calculate(const CpuLoad& prev, const CpuLoad& current);

#endif
