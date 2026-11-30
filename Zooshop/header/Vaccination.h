#pragma once
#include <string>

class Vaccination {
public:
    std::string vaccineName;
    std::string date;

    Vaccination(std::string name, std::string d);
};