#pragma once
#include <string>
#include "Enums.h"

class Product {
public:
    int id;
    std::string name;
    ProductCategory category; 
    AnimalSpecies targetSpecies; 
    int stock;
    double purchasePrice;
    double price;

    Product(int i, std::string n, ProductCategory cat, AnimalSpecies target, int s, double pPrice, double price);
};