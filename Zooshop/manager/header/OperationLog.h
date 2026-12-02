#pragma once
#include <string>
#include <vector>

class OperationLog {
public:
    std::vector<std::string> logs;
    void addLog(const std::string& action);
    std::string getTimeString();
};