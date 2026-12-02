#include "OperationLog.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

std::string OperationLog::getTimeString() {
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    struct tm parts;
    localtime_s(&parts, &now_c);

    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << parts.tm_hour << ":" 
        << std::setfill('0') << std::setw(2) << parts.tm_min << ":" 
        << std::setfill('0') << std::setw(2) << parts.tm_sec;
    return oss.str();
}

void OperationLog::addLog(const std::string& action) {
    logs.push_back("[" + getTimeString() + "] " + action);
}