#pragma once
#include <vector>
#include <string>
#include "Animal.h"
#include "Product.h"
#include "Order.h"
#include "Supplier.h"
#include "Customer.h"
#include "OperationLog.h"

class ShopManager {
public:
    std::vector<Animal> animals;
    std::vector<Product> products;
    std::vector<Order> orders;
    std::vector<Supplier> suppliers;
    std::vector<Customer> customers;
    OperationLog logger;
    
    double shopBalance;
    
    int nextAnimalId;
    int nextProductId;
    int nextSupplierId;
    int nextCustomerId;
    int streetAnimalCounter;

    ShopManager();
    bool sellItem(int productId, int qty);
    bool feedAnimal(int animalId);
    bool playWithAnimal(int animalId);
    void createOrder(int customerId);
    bool buyStock(int productId, int supplierId, int qty);
    bool buyAnimal(int supplierId, AnimalSpecies species, std::string name, double price);
    bool sellAnimal(int animalId, int customerId);
    void updateAnimalsState();
    void spawnStreetAnimal();
    bool vaccinateAnimal(int animalId);
    bool cureAnimal(int animalId);
    
    bool isAnimalNameTaken(const std::string& name);
    bool isProductNameTaken(const std::string& name);
    bool isSupplierNameTaken(const std::string& name);
};