#pragma once
#include <stdexcept>
#include <string>

class ShopException : public std::runtime_error {
public:
    explicit ShopException(const std::string& msg) : std::runtime_error(msg) {}
};