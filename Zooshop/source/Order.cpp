#include "Order.h"

Order::Order(int id, int custId, std::string stat)
    : orderId(id), customerId(custId), totalAmount(0.0), status(stat) {}

void Order::addItem(int productId, int qty, double price, bool isAnimal) {
    items.push_back(OrderItem(productId, qty, price, isAnimal));
    calculateTotal();
}

void Order::calculateTotal() {
    totalAmount = 0;
    for (const auto& item : items) {
        totalAmount += item.priceAtMoment * item.quantity;
    }
}