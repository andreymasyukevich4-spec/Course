#pragma once

class OrderItem {
public:
    int productId;
    int quantity;
    double priceAtMoment;
    bool isAnimal; 
    OrderItem(int pId, int qty, double price, bool animal);
};