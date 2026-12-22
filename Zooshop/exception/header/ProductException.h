#pragma once
#include "ShopException.h"

class ProductException : public ShopException {
public:
    explicit ProductException(const std::string& msg) : ShopException("Ошибка товара: " + msg) {}
};