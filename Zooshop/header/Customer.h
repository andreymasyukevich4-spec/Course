#pragma once
#include <string>
#include <vector>

class Customer {
public:
    int id;
    std::string fullName;
    std::string phone;
    std::vector<int> orderIds;

    Customer(int i, std::string name, std::string ph);
};