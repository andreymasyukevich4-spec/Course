#pragma once
#include <string>
#include <vector>

class Supplier {
public:
    int id;
    std::string name;
    std::string contactInfo;

    Supplier(int i, std::string n, std::string contact);
};