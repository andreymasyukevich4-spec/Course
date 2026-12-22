#pragma once
#include "ShopException.h"

class EmailException : public ShopException {
public:
    explicit EmailException(const std::string& msg) : ShopException("Ошибка почты: " + msg) {}
};