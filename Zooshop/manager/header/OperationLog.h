#pragma once
#include <string>
#include <vector>

class OperationLog {
public:
    std::vector<std::string> logs;
    int currentTimeSeconds = 0; 
    void addLog(const std::string& action);
    std::string getTimeString();
};