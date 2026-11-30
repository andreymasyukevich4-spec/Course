#include "ShopManager.h"
#include "Enums.h"
#include <cstdlib>

ShopManager::ShopManager() {
    shopBalance = 15000.0;
    nextAnimalId = 4;
    nextProductId = 8;
    nextSupplierId = 4;
    nextCustomerId = 4;
    streetAnimalCounter = 1;
    
    suppliers.push_back(Supplier(1, "ООО ЗооОпт", "8-800-111-22-33"));
    suppliers.push_back(Supplier(2, "ИП Иванов", "8-999-444-55-66"));
    suppliers.push_back(Supplier(3, "ЗооТрейд", "8-812-333-44-55"));
    
    customers.push_back(Customer(1, "Петров Петр", "+7-912-345-67-89"));
    customers.push_back(Customer(2, "Сидорова Анна", "+7-987-654-32-10"));
    customers.push_back(Customer(3, "Смирнов Олег", "+7-999-111-22-33"));

    animals.push_back(Animal(1, 1, "Барсик", AnimalSpecies::Cat, AnimalStatus::Healthy, "Здоров", 50, 5000.0));
    animals.push_back(Animal(2, 2, "Шарик", AnimalSpecies::Dog, AnimalStatus::Vaccinated, "Вакцинирован", 30, 7000.0));
    animals.push_back(Animal(3, 3, "Кеша", AnimalSpecies::Parrot, AnimalStatus::Healthy, "Здоров", 80, 3000.0));
    
    products.push_back(Product(1, "Корм для кошек", ProductCategory::Food, AnimalSpecies::Cat, 15, 300.0, 450.0));
    products.push_back(Product(2, "Корм для собак", ProductCategory::Food, AnimalSpecies::Dog, 10, 350.0, 500.0));
    products.push_back(Product(3, "Корм для попугаев", ProductCategory::Food, AnimalSpecies::Parrot, 20, 100.0, 150.0));
    products.push_back(Product(4, "Мышка на веревке", ProductCategory::Toy, AnimalSpecies::Cat, 30, 100.0, 200.0));
    products.push_back(Product(5, "Резиновая косточка", ProductCategory::Toy, AnimalSpecies::Dog, 25, 150.0, 250.0));
    products.push_back(Product(6, "Вакцина", ProductCategory::Medicine, AnimalSpecies::Dog, 50, 200.0, 300.0));
    products.push_back(Product(7, "Лекарство", ProductCategory::Medicine, AnimalSpecies::Dog, 50, 150.0, 250.0));
    
    logger.addLog("Система запущена.");
}

bool ShopManager::isAnimalNameTaken(const std::string& name) {
    for (const auto& a : animals) if (a.name == name) return true;
    return false;
}

bool ShopManager::isProductNameTaken(const std::string& name) {
    for (const auto& p : products) if (p.name == name) return true;
    return false;
}

bool ShopManager::isSupplierNameTaken(const std::string& name) {
    for (const auto& s : suppliers) if (s.name == name) return true;
    return false;
}

bool ShopManager::sellItem(int productId, int qty) {
    for (auto& p : products) {
        if (p.id == productId && p.stock >= qty) {
            p.stock -= qty;
            shopBalance += (p.price * qty);
            return true;
        }
    }
    return false;
}

bool ShopManager::feedAnimal(int animalId) {
    for (auto& a : animals) {
        if (a.id == animalId && a.isAlive() && !a.isSold()) {
            for (auto& p : products) {
                if (p.category == ProductCategory::Food && p.targetSpecies == a.species) {
                    if (p.stock > 0) {
                        p.stock -= 1;
                        a.feed();
                        a.addStatus("Сегодня", "Покормлен");
                        logger.addLog("Животное " + a.name + " покормлено (" + p.name + ")");
                        return true;
                    } else {
                        logger.addLog("Ошибка: Нет корма (" + p.name + ")");
                        return false;
                    }
                }
            }
        }
    }
    return false;
}

bool ShopManager::playWithAnimal(int animalId) {
    for (auto& a : animals) {
        if (a.id == animalId && a.isAlive() && !a.isSold()) {
            for (auto& p : products) {
                if (p.category == ProductCategory::Toy && p.targetSpecies == a.species) {
                    if (p.stock > 0) {
                        p.stock -= 1;
                        a.play();
                        a.addStatus("Сегодня", "Поиграл с игрушкой");
                        logger.addLog("С животным " + a.name + " поиграли (" + p.name + ")");
                        return true;
                    } else {
                        logger.addLog("Ошибка: Нет игрушек (" + p.name + ")");
                        return false;
                    }
                }
            }
        }
    }
    return false;
}

void ShopManager::createOrder(int customerId) {
    std::string custName = "Неизвестно";
    for (const auto& c : customers) if (c.id == customerId) custName = c.fullName;
    orders.push_back(Order(orders.size() + 1, customerId, "Оформлен"));
    logger.addLog("Создан заказ #" + std::to_string(orders.size()) + " для " + custName);
}

bool ShopManager::buyStock(int productId, int supplierId, int qty) {
    for (auto& p : products) {
        if (p.id == productId) {
            double totalCost = p.purchasePrice * qty;
            if (shopBalance >= totalCost) {
                shopBalance -= totalCost;
                p.stock += qty;
                std::string supName = "Неизвестно";
                for (const auto& s : suppliers) if (s.id == supplierId) supName = s.name;
                logger.addLog("Закупка: " + p.name + " x" + std::to_string(qty) + " у " + supName);
                return true;
            }
        }
    }
    return false;
}

bool ShopManager::buyAnimal(int supplierId, AnimalSpecies species, std::string name, double price) {
    double cost = price * 0.7;
    if (shopBalance >= cost) {
        shopBalance -= cost;
        animals.push_back(Animal(nextAnimalId++, supplierId, name, species, AnimalStatus::Healthy, "Здоров", 50, price));
        logger.addLog("Куплено животное " + name + " у поставщика за " + std::to_string((int)cost) + " руб.");
        return true;
    }
    return false;
}

bool ShopManager::sellAnimal(int animalId, int customerId) {
    for (auto& a : animals) {
        if (a.id == animalId && a.isAlive() && !a.isSold()) {
            if (a.status == AnimalStatus::Sick) {
                logger.addLog("Ошибка: Животное " + a.name + " больно!");
                return false;
            }
            if (a.satiety < 30) {
                logger.addLog("Ошибка: Животное " + a.name + " слишком голодное для продажи!");
                return false;
            }
            
            std::string custName = "Неизвестно";
            for (const auto& c : customers) if (c.id == customerId) custName = c.fullName;

            a.setStatus(AnimalStatus::Sold, "Продан");
            a.addStatus("Сегодня", "Продан: " + custName);
            shopBalance += a.price;
            logger.addLog("Продано животное " + a.name + " за " + std::to_string((int)a.price) + " (" + custName + ")");
            return true;
        }
    }
    return false;
}

void ShopManager::updateAnimalsState() {
    for (auto& a : animals) {
        if (a.isAlive() && !a.isSold()) {
            if (a.satiety <= 0) {
                a.setStatus(AnimalStatus::Dead, "Мертв");
                a.addStatus("Сегодня", "Умер от голода");
                logger.addLog("Животное " + a.name + " умерло от голода!");
            } else if (a.satiety < 20 && a.status == AnimalStatus::Healthy) {
                a.setStatus(AnimalStatus::Sick, "Болен");
                a.addStatus("Сегодня", "Заболел");
                logger.addLog("Животное " + a.name + " заболело!");
            }
        }
    }
}

void ShopManager::spawnStreetAnimal() {
    int r = rand() % 2;
    AnimalSpecies sp = (r == 0) ? AnimalSpecies::Dog : AnimalSpecies::Cat;
    std::string baseName = (sp == AnimalSpecies::Dog) ? "Пес" : "Кот";
    std::string name = baseName + " " + std::to_string(streetAnimalCounter++);
    
    animals.push_back(Animal(nextAnimalId++, 0, name, sp, AnimalStatus::Healthy, "Голодный", 5, 1000.0));
    logger.addLog("Найден на улице: " + name);
}

bool ShopManager::vaccinateAnimal(int animalId) {
    for (auto& a : animals) {
        if (a.id == animalId && a.isAlive() && !a.isSold()) {
            for (auto& p : products) {
                if (p.category == ProductCategory::Medicine && p.name.find("Вакцина") != std::string::npos) {
                    if (p.stock > 0) {
                        p.stock -= 1;
                        a.addVaccination("Комплексная", "Сегодня");
                        a.setStatus(AnimalStatus::Vaccinated, "Вакцинирован");
                        a.addStatus("Сегодня", "Вакцинирован");
                        logger.addLog("Животное " + a.name + " вакцинировано.");
                        return true;
                    } else {
                        logger.addLog("Ошибка: Нет вакцин на складе!");
                        return false;
                    }
                }
            }
        }
    }
    return false;
}

bool ShopManager::cureAnimal(int animalId) {
    for (auto& a : animals) {
        if (a.id == animalId && a.isAlive() && a.status == AnimalStatus::Sick) {
            for (auto& p : products) {
                if (p.category == ProductCategory::Medicine && p.name.find("Лекарство") != std::string::npos) {
                    if (p.stock > 0) {
                        p.stock -= 1;
                        a.setStatus(AnimalStatus::Healthy, "Здоров");
                        a.addStatus("Сегодня", "Вылечен");
                        logger.addLog("Животное " + a.name + " вылечено.");
                        return true;
                    } else {
                        logger.addLog("Ошибка: Нет лекарств на складе!");
                        return false;
                    }
                }
            }
        }
    }
    return false;
}