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
    suppliers.push_back(Supplier(2, "ИП Иванов", "+375-29-444-55-66"));
    suppliers.push_back(Supplier(3, "ЗооТрейд", "+375-33-333-44-55"));
    
    customers.push_back(Customer(1, "Петров Петр", "+375-29-345-67-89"));
    customers.push_back(Customer(2, "Сидорова Анна", "+375-44-654-32-10"));
    customers.push_back(Customer(3, "Смирнов Олег", "+375-25-111-22-33"));

    Animal a1(1, 1, "Барсик", AnimalSpecies::Cat, AnimalBreed::Cat_British, AnimalStatus::Healthy, "Здоров", 50, 1, 5000.0);
    a1.history[0].time = "10:00:00";
    animals.push_back(a1);

    Animal a2(2, 2, "Шарик", AnimalSpecies::Dog, AnimalBreed::Dog_Husky, AnimalStatus::Vaccinated, "Вакцинирован", 30, 2, 7000.0);
    a2.history[0].time = "10:05:00";
    animals.push_back(a2);

    Animal a3(3, 3, "Кеша", AnimalSpecies::Parrot, AnimalBreed::None, AnimalStatus::Healthy, "Здоров", 80, 3, 3000.0);
    a3.history[0].time = "10:10:00";
    animals.push_back(a3);
    
    products.push_back(Product(1, "Корм для кошек", ProductCategory::Food, AnimalSpecies::Cat, 15, 300.0, 450.0));
    products.push_back(Product(2, "Корм для собак", ProductCategory::Food, AnimalSpecies::Dog, 10, 350.0, 500.0));
    products.push_back(Product(3, "Корм для попугаев", ProductCategory::Food, AnimalSpecies::Parrot, 20, 100.0, 150.0));
    products.push_back(Product(4, "Мышка на веревке", ProductCategory::Toy, AnimalSpecies::Cat, 30, 100.0, 200.0));
    products.push_back(Product(5, "Резиновая косточка", ProductCategory::Toy, AnimalSpecies::Dog, 25, 150.0, 250.0));
    products.push_back(Product(6, "Вакцина", ProductCategory::Medicine, AnimalSpecies::Dog, 50, 200.0, 300.0));
    products.push_back(Product(7, "Лекарство", ProductCategory::Medicine, AnimalSpecies::Dog, 50, 150.0, 250.0));
    
    logger.addLog("Система запущена.");
}

std::string ShopManager::getCageTypeName(AnimalSpecies species) {
    switch (species) {
        case AnimalSpecies::Fish: return "Аквариум";
        case AnimalSpecies::Parrot: return "Клетка";
        case AnimalSpecies::GuineaPig: return "Террариум";
        case AnimalSpecies::Cat: return "Вольер";
        case AnimalSpecies::Dog: return "Будка";
        default: return "Клетка";
    }
}

double ShopManager::getCagePrice(AnimalSpecies species) {
    switch (species) {
        case AnimalSpecies::Fish: return 500.0;
        case AnimalSpecies::Parrot: return 1000.0;
        case AnimalSpecies::GuineaPig: return 1500.0;
        case AnimalSpecies::Cat: return 3000.0;
        case AnimalSpecies::Dog: return 5000.0;
        default: return 1000.0;
    }
}

bool ShopManager::isCageFull(int cageId, AnimalSpecies species) {
    int count = 0;
    int limit = 1;
    
    if (species == AnimalSpecies::Fish) limit = 5;
    else if (species == AnimalSpecies::Parrot) limit = 2;
    else if (species == AnimalSpecies::GuineaPig) limit = 3;

    for (const auto& a : animals) {
        if (a.cageId == cageId && a.species == species && a.isAlive() && !a.isSold()) {
            count++;
        }
    }
    return count >= limit;
}

int ShopManager::getFreeCage(AnimalSpecies species, bool buyNew) {
    int maxCages = 30;
    for (int i = 1; i <= maxCages; i++) {
        if (!isCageFull(i, species)) {
            bool occupiedByOther = false;
            for (const auto& a : animals) {
                if (a.cageId == i && a.isAlive() && !a.isSold() && a.species != species) occupiedByOther = true;
            }
            if (!occupiedByOther) return i;
        }
    }
    
    if (buyNew) {
        double price = getCagePrice(species);
        if (shopBalance >= price) {
            shopBalance -= price;
            maxCages++;
            logger.addLog("Куплено новое место: " + getCageTypeName(species) + " " + std::to_string(maxCages));
            return maxCages;
        } else {
            logger.addLog("Ошибка: Недостаточно средств для покупки " + getCageTypeName(species));
            return -1;
        }
    }
    return -1;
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

bool ShopManager::sellItem(int productId, int qty, int customerId) {
    for (auto& p : products) {
        if (p.id == productId && p.stock >= qty) {
            p.stock -= qty;
            double total = p.price * qty;
            shopBalance += total;
            
            std::string custName = "Неизвестно";
            for (const auto& c : customers) if (c.id == customerId) custName = c.fullName;
            
            logger.addLog("Продан товар: " + p.name + " x" + std::to_string(qty) + " за " + std::to_string((int)total) + " руб. (" + custName + ")");
            
            if (customers.size() > 0) {
                for (auto& c : customers) {
                    if (c.id == customerId) {
                        orders.push_back(Order(orders.size() + 1, customerId, "Оплачен"));
                        orders.back().addItem(productId, qty, p.price, false);
                        break;
                    }
                }
            }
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
                        a.addStatus("Сегодня", logger.getTimeString(), "Покормлен");
                        logger.addLog("Животное " + a.name + " покормлено");
                        return true;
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
                        a.addStatus("Сегодня", logger.getTimeString(), "Поиграл с игрушкой");
                        logger.addLog("С животным " + a.name + " поиграли");
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool ShopManager::buyStock(int productId, int supplierId, int qty) {
    for (auto& p : products) {
        if (p.id == productId) {
            double totalCost = p.purchasePrice * qty;
            if (shopBalance >= totalCost) {
                shopBalance -= totalCost;
                p.stock += qty;
                logger.addLog("Закупка: " + p.name + " x" + std::to_string(qty));
                return true;
            }
        }
    }
    return false;
}

bool ShopManager::buyAnimal(int supplierId, AnimalSpecies species, AnimalBreed breed, std::string name, int cageId, double price) {
    double cost = price * 0.7;
    if (shopBalance >= cost) {
        shopBalance -= cost;
        Animal newAnimal(nextAnimalId++, supplierId, name, species, breed, AnimalStatus::Healthy, "Здоров", 50, cageId, price);
        newAnimal.history[0].time = logger.getTimeString();
        animals.push_back(newAnimal);
        logger.addLog("Куплено животное " + name + " у поставщика");
        return true;
    }
    return false;
}

bool ShopManager::sellAnimal(int animalId, int customerId, bool withCage) {
    for (auto& a : animals) {
        if (a.id == animalId && a.isAlive() && !a.isSold()) {
            if (a.status == AnimalStatus::Sick || a.satiety < 30) return false;
            
            std::string custName = "Неизвестно";
            for (const auto& c : customers) if (c.id == customerId) custName = c.fullName;

            a.setStatus(AnimalStatus::Sold, "Продан");
            a.addStatus("Сегодня", logger.getTimeString(), "Продан: " + custName);
            shopBalance += a.price;
            
            if (withCage) {
                shopBalance += getCagePrice(a.species) * 0.5;
                logger.addLog("Продано животное " + a.name + " с клеткой (" + getCageTypeName(a.species) + ") за " + std::to_string((int)(a.price + getCagePrice(a.species) * 0.5)) + " руб. (" + custName + ")");
            } else {
                logger.addLog("Продано животное " + a.name + " за " + std::to_string((int)a.price) + " руб. (" + custName + ")");
            }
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
                a.addStatus("Сегодня", logger.getTimeString(), "Умер от голода");
                logger.addLog("Животное " + a.name + " умерло!");
            } else if (a.satiety < 20 && a.status == AnimalStatus::Healthy) {
                a.setStatus(AnimalStatus::Sick, "Болен");
                a.addStatus("Сегодня", logger.getTimeString(), "Заболел");
                logger.addLog("Животное " + a.name + " заболело!");
            }
        }
    }
}

void ShopManager::spawnStreetAnimal() {
    int r = rand() % 2;
    AnimalSpecies sp = (r == 0) ? AnimalSpecies::Dog : AnimalSpecies::Cat;
    int freeCage = getFreeCage(sp, false);
    
    if (freeCage == -1) {
        logger.addLog("Ошибка: Нет свободных мест для " + getCageTypeName(sp));
        return;
    }
    
    AnimalBreed br = (sp == AnimalSpecies::Dog) ? AnimalBreed::Dog_Mestizo : AnimalBreed::Cat_Mestizo;
    std::string name = (sp == AnimalSpecies::Dog ? "Пес" : "Кот") + std::to_string(streetAnimalCounter++);
    
    Animal newAnimal(nextAnimalId++, 0, name, sp, br, AnimalStatus::Healthy, "Голодный", 5, freeCage, 1000.0);
    newAnimal.history[0].time = logger.getTimeString();
    animals.push_back(newAnimal);
    
    logger.addLog("Найден на улице: " + name + " (" + getCageTypeName(sp) + " " + std::to_string(freeCage) + ")");
}

bool ShopManager::vaccinateAnimal(int animalId) {
    for (auto& a : animals) {
        if (a.id == animalId && a.isAlive() && !a.isSold()) {
            for (auto& p : products) {
                if (p.category == ProductCategory::Medicine && p.name.find("Вакцина") != std::string::npos && p.stock > 0) {
                    p.stock -= 1;
                    a.addVaccination("Комплексная", "Сегодня");
                    a.setStatus(AnimalStatus::Vaccinated, "Вакцинирован");
                    a.addStatus("Сегодня", logger.getTimeString(), "Вакцинирован");
                    logger.addLog("Животное " + a.name + " вакцинировано");
                    return true;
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
                if (p.category == ProductCategory::Medicine && p.name.find("Лекарство") != std::string::npos && p.stock > 0) {
                    p.stock -= 1;
                    a.setStatus(AnimalStatus::Healthy, "Здоров");
                    a.addStatus("Сегодня", logger.getTimeString(), "Вылечен");
                    logger.addLog("Животное " + a.name + " вылечено");
                    return true;
                }
            }
        }
    }
    return false;
}