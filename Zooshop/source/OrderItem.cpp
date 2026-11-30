#include "OrderItem.h"

OrderItem::OrderItem(int pId, int qty, double price, bool animal)
    : productId(pId), quantity(qty), priceAtMoment(price), isAnimal(animal) {}