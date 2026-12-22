#pragma once
#include "ShopException.h"

class OrderException : public ShopException {
public:
    explicit OrderException(const std::string& msg) : ShopException("Ошибка заказа: " + msg) {}
};