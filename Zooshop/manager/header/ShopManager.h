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
    int nextProductId;
    int nextSupplierId;
    int nextCustomerId;
    int streetAnimalCounter;
    
    int nextAnimalId;   
    int idCounterDog;
    int idCounterCat;
    int idCounterParrot;
    int idCounterFish;
    int idCounterGuineaPig;

    ShopManager();
    bool sellItem(int productId, int qty, int customerId);
    bool feedAnimal(int animalId);
    bool playWithAnimal(int animalId);
    bool buyStock(int productId, int supplierId, int qty);
    bool buyAnimal(int supplierId, AnimalSpecies species, AnimalBreed breed, std::string name, int cageId, double price);
    bool sellAnimal(int animalId, int customerId, bool withCage);
    void updateAnimalsState();
    void spawnStreetAnimal();
    bool vaccinateAnimal(int animalId);
    bool cureAnimal(int animalId);
    bool sendVaccinationReminder(int animalId);
    
    bool moveAnimalToCage(int animalId, int newCageId);
    int getFreeCage(AnimalSpecies species, bool buyNew);
    int getCageLimit(AnimalSpecies species);
    std::string getCageTypeName(AnimalSpecies species);
    double getCagePrice(AnimalSpecies species);
    int generateSerial(AnimalSpecies species);
    bool hasCageInStock(AnimalSpecies species);
    
    bool isAnimalNameTaken(const std::string& name);
    bool isProductNameTaken(const std::string& name);
    bool isSupplierNameTaken(const std::string& name);
    void checkAndSendReminders();
    bool sendEmail(const std::string& to, const std::string& subject, const std::string& body);
};