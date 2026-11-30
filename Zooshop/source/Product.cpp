#include "Product.h"

Product::Product(int i, std::string n, ProductCategory cat, AnimalSpecies target, int s, double pPrice, double price)
    : id(i), name(n), category(cat), targetSpecies(target), stock(s), purchasePrice(pPrice), price(price) {}