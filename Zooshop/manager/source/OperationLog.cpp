#include "OperationLog.h"
#include <iomanip>
#include <sstream>

std::string OperationLog::getTimeString() {
    int hours = 8 + (currentTimeSeconds / 3600);
    int minutes = (currentTimeSeconds / 60) % 60;
    int seconds = currentTimeSeconds % 60;
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << hours << ":" 
        << std::setfill('0') << std::setw(2) << minutes << ":" 
        << std::setfill('0') << std::setw(2) << seconds;
    return oss.str();
}

void OperationLog::addLog(const std::string& action) {
    logs.push_back("[" + getTimeString() + "] " + action);
    currentTimeSeconds += 60; 
}