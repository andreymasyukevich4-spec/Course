#pragma once
#include "ShopException.h"

class AnimalException : public ShopException {
public:
    explicit AnimalException(const std::string& msg) : ShopException("Ошибка животного: " + msg) {}
};