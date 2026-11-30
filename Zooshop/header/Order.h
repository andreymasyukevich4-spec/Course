#pragma once
#include <vector>
#include <string>
#include "OrderItem.h"

class Order {
public:
    int orderId;
    int customerId;
    std::vector<OrderItem> items;
    double totalAmount; 
    std::string status;

    Order(int id, int custId, std::string stat);
    void addItem(int productId, int qty, double price, bool isAnimal);
    void calculateTotal();
};