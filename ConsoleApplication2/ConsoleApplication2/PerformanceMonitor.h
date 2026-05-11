#ifndef PERFORMANCE_MONITOR_H
#define PERFORMANCE_MONITOR_H

#include <chrono>
#include <string>
using namespace std;

class PerformanceMonitor {
private:
    chrono::high_resolution_clock::time_point startTime;
    chrono::high_resolution_clock::time_point endTime;

public:
    void start();
    void stop();
    double getMicroseconds() const;
    void printResult(string operationName) const;
};

#endif
