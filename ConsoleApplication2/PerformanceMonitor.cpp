#include "PerformanceMonitor.h"
#include <iostream>
#include <iomanip>
using namespace std;

void PerformanceMonitor::start() {
    startTime = chrono::high_resolution_clock::now();
}

void PerformanceMonitor::stop() {
    endTime = chrono::high_resolution_clock::now();
}

double PerformanceMonitor::getMicroseconds() const {
    return chrono::duration<double, micro>(endTime - startTime).count();
}

void PerformanceMonitor::printResult(string operationName) const {
    cout << fixed << setprecision(3);
    cout << operationName << " took " << getMicroseconds() << " microseconds" << endl;
}
