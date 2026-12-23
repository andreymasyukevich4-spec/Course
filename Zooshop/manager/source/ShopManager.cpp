#include "ShopManager.h"
#include "Enums.h"
#include "AnimalException.h"
#include "ProductException.h"
#include "OrderException.h"
#include "EmailException.h"
#include <thread>
#include <atomic>
#include <fstream>
#include <sstream>
#include <random>
#include <ctime>
#include <curl/curl.h>

static size_t payload_source(void* ptr, size_t size, size_t nmemb, void* userp) {
    std::string* data = static_cast<std::string*>(userp);
    size_t max = size * nmemb;
    if (data->empty()) return 0;
    size_t len = (max < data->size()) ? max : data->size();
    memcpy(ptr, data->data(), len);
    data->erase(0, len);
    return len;
}

int ShopManager::randomInt(int maxValue) {
    if (maxValue <= 0) return 0;
    static std::mt19937 gen(static_cast<unsigned int>(std::time(nullptr)));
    std::uniform_int_distribution<> dis(0, maxValue - 1);
    return dis(gen);
}

ShopManager::ShopManager() {
    shopBalance = 15000.0;
    nextProductId = 20;
    nextSupplierId = 7;
    nextCustomerId = 7;
    streetAnimalCounter = 1;
    nextAnimalId = 1;

    idCounterDog = 1;
    idCounterCat = 1;
    idCounterParrot = 1;
    idCounterFish = 1;
    idCounterGuineaPig = 1;

    suppliers.push_back(Supplier(1, "ООО ЗооОпт", "+375 (29) 111-22-33"));
    suppliers.push_back(Supplier(2, "ИП Иванов", "+375 (29) 444-55-66"));
    suppliers.push_back(Supplier(3, "ЗооТрейд", "+375 (33) 333-44-55"));
    suppliers.push_back(Supplier(4, "ИП Петров", "+375 (25) 777-88-99"));
    suppliers.push_back(Supplier(5, "ЗооМир", "+375 (29) 123-45-67"));
    suppliers.push_back(Supplier(6, "АкваЛэнд", "+375 (44) 555-66-77"));

    customers.push_back(Customer(1, "Петров Петр", "+375 (29) 345-67-89"));
    customers.push_back(Customer(2, "Сидорова Анна", "+375 (44) 654-32-10"));
    customers.push_back(Customer(3, "Смирнов Олег", "+375 (25) 111-22-33"));
    customers.push_back(Customer(4, "Кузнецов Иван", "+375 (33) 999-88-77"));
    customers.push_back(Customer(5, "Попова Елена", "+375 (29) 333-22-11"));
    customers.push_back(Customer(6, "Волков Дмитрий", "+375 (44) 000-11-22"));

    Animal a1(generateSerial(AnimalSpecies::Cat), 1, "Барсик", AnimalSpecies::Cat, AnimalBreed::Cat_British, AnimalStatus::Healthy, "Здоров", 50, 1, 5000.0);
    a1.history[0].time = "10:00:00";
    animals.push_back(a1);

    Animal a2(generateSerial(AnimalSpecies::Dog), 2, "Шарик", AnimalSpecies::Dog, AnimalBreed::Dog_Husky, AnimalStatus::Vaccinated, "Вакцинирован", 30, 2, 7000.0);
    a2.history[0].time = "10:05:00";
    animals.push_back(a2);

    Animal a3(generateSerial(AnimalSpecies::Parrot), 3, "Кеша", AnimalSpecies::Parrot, AnimalBreed::None, AnimalStatus::Healthy, "Здоров", 80, 3, 3000.0);
    a3.history[0].time = "10:10:00";
    animals.push_back(a3);

    products.push_back(Product(1, "Корм для кошек", ProductCategory::Food, AnimalSpecies::Cat, 15, 300.0, 450.0));
    products.push_back(Product(2, "Корм для собак", ProductCategory::Food, AnimalSpecies::Dog, 10, 350.0, 500.0));
    products.push_back(Product(3, "Корм для попугаев", ProductCategory::Food, AnimalSpecies::Parrot, 20, 100.0, 150.0));
    products.push_back(Product(4, "Корм для рыбок", ProductCategory::Food, AnimalSpecies::Fish, 30, 50.0, 100.0));
    products.push_back(Product(5, "Корм для свинок", ProductCategory::Food, AnimalSpecies::GuineaPig, 25, 80.0, 150.0));

    products.push_back(Product(6, "Мышка на веревке", ProductCategory::Toy, AnimalSpecies::Cat, 30, 100.0, 200.0));
    products.push_back(Product(7, "Резиновая косточка", ProductCategory::Toy, AnimalSpecies::Dog, 25, 150.0, 250.0));
    products.push_back(Product(8, "Колокольчик", ProductCategory::Toy, AnimalSpecies::Parrot, 40, 50.0, 100.0));
    products.push_back(Product(9, "Замок для аквариума", ProductCategory::Toy, AnimalSpecies::Fish, 15, 200.0, 350.0));
    products.push_back(Product(10, "Тоннель", ProductCategory::Toy, AnimalSpecies::GuineaPig, 20, 150.0, 250.0));

    products.push_back(Product(11, "Будка", ProductCategory::Cage, AnimalSpecies::Dog, 2, 3000.0, 5000.0));
    products.push_back(Product(12, "Вольер", ProductCategory::Cage, AnimalSpecies::Cat, 2, 2000.0, 3500.0));
    products.push_back(Product(13, "Клетка", ProductCategory::Cage, AnimalSpecies::Parrot, 2, 800.0, 1500.0));
    products.push_back(Product(14, "Аквариум", ProductCategory::Cage, AnimalSpecies::Fish, 2, 400.0, 800.0));
    products.push_back(Product(15, "Террариум", ProductCategory::Cage, AnimalSpecies::GuineaPig, 2, 1000.0, 2000.0));

    products.push_back(Product(16, "Вакцина", ProductCategory::Medicine, AnimalSpecies::Dog, 50, 200.0, 300.0));
    products.push_back(Product(17, "Лекарство", ProductCategory::Medicine, AnimalSpecies::Dog, 50, 150.0, 250.0));

    logger.addLog("Система запущена.");
}

int ShopManager::generateSerial(AnimalSpecies species) {
    int prefix = 350000;
    int speciesCode = 0;
    int count = 0;

    switch (species) {
        case AnimalSpecies::Dog: speciesCode = 1000; count = idCounterDog++; break;
        case AnimalSpecies::Cat: speciesCode = 2000; count = idCounterCat++; break;
        case AnimalSpecies::Parrot: speciesCode = 3000; count = idCounterParrot++; break;
        case AnimalSpecies::Fish: speciesCode = 4000; count = idCounterFish++; break;
        case AnimalSpecies::GuineaPig: speciesCode = 5000; count = idCounterGuineaPig++; break;
    }
    return prefix + speciesCode + count;
}

int ShopManager::getCageLimit(AnimalSpecies species) {
    switch (species) {
        case AnimalSpecies::Fish: return 5;
        case AnimalSpecies::Parrot: return 3;
        case AnimalSpecies::GuineaPig: return 3;
        default: return 1;
    }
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

bool ShopManager::moveAnimalToCage(int animalId, int newCageId) {
    Animal* targetAnimal = nullptr;
    for (auto& a : animals) if (a.id == animalId) targetAnimal = &a;

    if (!targetAnimal) return false;

    int countInCage = 0;
    for (const auto& a : animals) {
        if (a.cageId == newCageId && a.species == targetAnimal->species && a.isAlive() && !a.isSold() && a.id != animalId) {
            countInCage++;
        }
    }

    if (countInCage >= getCageLimit(targetAnimal->species)) {
        throw AnimalException("клетка " + std::to_string(newCageId) + " переполнена");
    }

    targetAnimal->cageId = newCageId;
    logger.addLog(targetAnimal->name + " перемещен в " + getCageTypeName(targetAnimal->species) + " " + std::to_string(newCageId));
    return true;
}

bool ShopManager::hasCageInStock(AnimalSpecies species) {
    std::string cageName = getCageTypeName(species);
    for (const auto& p : products) {
        if (p.name == cageName && p.stock > 0) return true;
    }
    return false;
}

int ShopManager::getFreeCage(AnimalSpecies species, bool buyNew) {
    int maxCages = 30;
    for (int i = 1; i <= maxCages; i++) {
        int count = 0;
        bool occupiedByOther = false;
        for (const auto& a : animals) {
            if (a.cageId == i) {
                if (a.species == species && a.isAlive() && !a.isSold()) count++;
                else if (a.species != species && a.isAlive() && !a.isSold()) occupiedByOther = true;
            }
        }
        if (!occupiedByOther && count < getCageLimit(species)) return i;
    }

    if (buyNew) {
        std::string cageName = getCageTypeName(species);
        for (auto& p : products) {
            if (p.name == cageName && p.stock > 0) {
                p.stock -= 1;
                maxCages++;
                logger.addLog("Установлено новое место: " + cageName + " " + std::to_string(maxCages));
                return maxCages;
            }
        }
        throw AnimalException("нет свободных " + cageName + " на складе");
    }
    return -1;
}

bool ShopManager::isAnimalNameTaken(const std::string& name) {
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
    throw ProductException("товар не найден или недостаточно на складе");
}

bool ShopManager::feedAnimal(int animalId) {
    for (auto& a : animals) {
        if (a.id == animalId && a.isAlive() && !a.isSold()) {
            if (a.satiety >= 100) {
                throw AnimalException(a.name + " уже сыт на 100%, кормить не нужно");
            }
            for (auto& p : products) {
                if (p.category == ProductCategory::Food && p.targetSpecies == a.species) {
                    if (p.stock > 0) {
                        p.stock -= 1;
                        a.feed();
                        a.addStatus("Сегодня", logger.getTimeString(), "Покормлен");
                        logger.addLog(getCageTypeName(a.species) + " " + std::to_string(a.cageId) + ": " + a.name + " покормлен");
                        return true;
                    } else {
                        throw ProductException("нет корма для " + a.name);
                    }
                }
            }
        }
    }
    throw AnimalException("животное не найдено");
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
                        logger.addLog(getCageTypeName(a.species) + " " + std::to_string(a.cageId) + ": " + a.name + " поиграл");
                        return true;
                    } else {
                        throw ProductException("нет игрушек для " + a.name);
                    }
                }
            }
        }
    }
    throw AnimalException("животное не найдено");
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
            } else {
               throw OrderException("Не хватает средств для покупки товара: " + p.name);
            }
        }
    }
    throw ProductException("товар не найден");
}

bool ShopManager::buyAnimal(int supplierId, AnimalSpecies species, AnimalBreed breed, std::string name, int cageId, double price) {
    double cost = price * 0.7;
    if (shopBalance >= cost) {
        shopBalance -= cost;
        int newId = generateSerial(species);
        Animal newAnimal(newId, supplierId, name, species, breed, AnimalStatus::Healthy, "Здоров", 50, cageId, price);
        newAnimal.history[0].time = logger.getTimeString();
        animals.push_back(newAnimal);
        logger.addLog("Куплено животное " + name + " (Сер. номер: " + std::to_string(newId) + ")");
        return true;
    }
    throw OrderException("Не хватает средств для покупки животного");
}

bool ShopManager::sellAnimal(int animalId, int customerId, bool withCage) {
    for (auto& a : animals) {
        if (a.id == animalId && a.isAlive() && !a.isSold()) {
            if (a.status == AnimalStatus::Sick || a.satiety < 30) {
                throw AnimalException("животное больно или слишком голодное для продажи");
            }
            if (withCage) {
                std::string cageName = getCageTypeName(a.species);
                bool hasCage = false;
                for (const auto& p : products) {
                    if (p.name == cageName && p.stock > 0) {
                        hasCage = true;
                        break;
                    }
                }
                if (!hasCage) {
                    throw AnimalException("на складе нет свободного " + cageName + " для продажи");
                }
            }

            std::string custName = "Неизвестно";
            for (const auto& c : customers) if (c.id == customerId) custName = c.fullName;
            a.setStatus(AnimalStatus::Sold, "Продан");
            a.addStatus("Сегодня", logger.getTimeString(), "Продан: " + custName);
            shopBalance += a.price;
            if (withCage) {
                std::string cageName = getCageTypeName(a.species);
                for (auto& p : products) {
                    if (p.name == cageName && p.stock > 0) {
                        p.stock -= 1;
                        logger.addLog("Списана 1 ед. " + cageName + " со склада (продажа с животным).");
                        break;
                    }
                }
                shopBalance += getCagePrice(a.species) * 0.5;
                logger.addLog("[" + std::to_string(a.id) + "] Продано животное " + a.name + " с клеткой (" + cageName + ") за " + std::to_string((int)(a.price + getCagePrice(a.species) * 0.5)) + " руб. (" + custName + ")");
            } else {
                logger.addLog("[" + std::to_string(a.id) + "] Продано животное " + a.name + " за " + std::to_string((int)a.price) + " руб. (" + custName + ")");
            }
            return true;
        }
    }
    throw AnimalException("животное не найдено");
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
    int r = randomInt(2);
    AnimalSpecies sp = (r == 0) ? AnimalSpecies::Dog : AnimalSpecies::Cat;
    if (!hasCageInStock(sp)) {
        throw AnimalException("нет свободных " + getCageTypeName(sp) + " на складе");
    }
    int freeCage = getFreeCage(sp, true);
    if (freeCage == -1) return;
    AnimalBreed br = (sp == AnimalSpecies::Dog) ? AnimalBreed::Dog_Mestizo : AnimalBreed::Cat_Mestizo;
    std::string name = (sp == AnimalSpecies::Dog ? "Пес" : "Кот") + std::to_string(streetAnimalCounter++);
    int newId = generateSerial(sp);
    Animal newAnimal(newId, 0, name, sp, br, AnimalStatus::Healthy, "Голодный", 5, freeCage, 1000.0);
    newAnimal.history[0].time = logger.getTimeString();
    animals.push_back(newAnimal);
    logger.addLog("Найден на улице: " + name + " (" + getCageTypeName(sp) + " " + std::to_string(freeCage) + ")");
}

bool ShopManager::vaccinateAnimal(int animalId) {
    for (auto& a : animals) {
        if (a.id == animalId && a.isAlive() && !a.isSold()) {
            if (!a.vaccinations.empty()) {
                throw AnimalException(a.name + " уже вакцинирован, повторно вакцинировать нельзя");
            }
            for (auto& p : products) {
                if (p.category == ProductCategory::Medicine && p.name.find("Вакцина") != std::string::npos && p.stock > 0) {
                    p.stock -= 1;
                    a.addVaccination("Комплексная", "Сегодня");
                    a.setStatus(AnimalStatus::Vaccinated, "Вакцинирован");
                    a.addStatus("Сегодня", logger.getTimeString(), "Вакцинирован");
                    logger.addLog(getCageTypeName(a.species) + " " + std::to_string(a.cageId) + ": " + a.name + " вакцинирован");
                    return true;
                } else if (p.category == ProductCategory::Medicine && p.name.find("Вакцина") != std::string::npos && p.stock <= 0) {
                    throw ProductException("нет вакцин на складе");
                }
            }
        }
    }
    throw AnimalException("животное не найдено");
}

bool ShopManager::cureAnimal(int animalId) {
    for (auto& a : animals) {
        if (a.id == animalId && a.isAlive() && a.status == AnimalStatus::Sick) {
            for (auto& p : products) {
                if (p.category == ProductCategory::Medicine && p.name.find("Лекарство") != std::string::npos && p.stock > 0) {
                    p.stock -= 1;
                    a.setStatus(AnimalStatus::Healthy, "Здоров");
                    a.addStatus("Сегодня", logger.getTimeString(), "Вылечен");
                    logger.addLog(getCageTypeName(a.species) + " " + std::to_string(a.cageId) + ": " + a.name + " вылечен");
                    return true;
                } else if (p.category == ProductCategory::Medicine && p.name.find("Лекарство") != std::string::npos && p.stock <= 0) {
                    throw ProductException("нет лекарств на складе");
                }
            }
        }
    }
    throw AnimalException("животное не найдено или не болеет");
}

bool ShopManager::sendEmail(const std::string& to, const std::string& subject, const std::string& body) {
    CURL* curl = curl_easy_init();
    if (!curl) throw EmailException("не удалось инициализировать curl");
    curl_easy_setopt(curl, CURLOPT_SSLVERSION, CURL_SSLVERSION_TLSv1_2);

    const char* smtp_url = "smtps://smtp.mail.ru:465";
    const char* username = "andrey.masyukevich.07mail.com@mail.ru";
    std::ifstream pf("C:/Users/Omen/Desktop/Cursach/email_password.txt");
    std::string password_str;
    std::getline(pf, password_str);
    pf.close();
    if (password_str.empty()) throw EmailException("не задан пароль почты");
    const char* password = password_str.c_str();
    std::string from_addr = "<" + std::string(username) + ">";
    std::string email = "To: " + to + "\r\n"
                        "From: ZooShop <" + std::string(username) + ">\r\n"
                        "Subject: " + subject + "\r\n"
                        "Content-Type: text/html; charset=UTF-8\r\n"
                        "\r\n" + body + "\r\n";

    struct curl_slist* recipients = NULL;
    recipients = curl_slist_append(recipients, ("<" + to + ">").c_str());

    curl_easy_setopt(curl, CURLOPT_URL, smtp_url);
    curl_easy_setopt(curl, CURLOPT_USERNAME, username);
    curl_easy_setopt(curl, CURLOPT_PASSWORD, password);
    curl_easy_setopt(curl, CURLOPT_MAIL_FROM, from_addr.c_str());
    curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
    curl_easy_setopt(curl, CURLOPT_READFUNCTION, payload_source);
    curl_easy_setopt(curl, CURLOPT_READDATA, &email);
    curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L); 
    curl_easy_setopt(curl, CURLOPT_SSLVERSION, CURL_SSLVERSION_TLSv1_2);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 5L);

    CURLcode res = curl_easy_perform(curl);
    curl_slist_free_all(recipients);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK && res != CURLE_SEND_ERROR) {
        throw EmailException(curl_easy_strerror(res));
    }
    return true;
}

bool ShopManager::sendVaccinationReminder(int animalId) {
    for (auto& a : animals) {
        if (a.id == animalId) {
            if (!a.isAlive() || !a.isSold()) {
                throw EmailException("напоминание можно отправить только для проданного животного");
            }
            if (a.reminderVaccinationSent) {
                throw EmailException("напоминание уже отправлено");
            }
            std::string subject = "Напоминание о вакцинации для " + a.name;
            std::string body =
                "<html><body style='font-family: Arial, sans-serif; background:#f4f4f4; padding:20px;'>"
                "<div style='max-width:600px; margin:auto; background:#ffffff; border-radius:10px; padding:30px; box-shadow:0 2px 10px rgba(0,0,0,0.1);'>"
                "<h2 style='color:#2a9d8f;'>Зоомагазин \"ЗооМир\"</h2>"
                "<hr style='border:none; border-top:1px solid #ddd;'/>"
                "<p>Здравствуйте!</p>"
                "<p>Напоминаем, что животное <b>" + a.name + "</b> (сер. номер <b>" + std::to_string(a.id) + "</b>) нуждается в вакцинации.</p>"
                "<p>Пожалуйста, свяжитесь с нами для записи на прививку.</p>"
                "<p style='color:#888; font-size:12px;'>С уважением,<br/>Зоомагазин \"ЗооМир\"</p>"
                "</div></body></html>";
            if (sendEmail("andrey.masyukevich.07mail.com@mail.ru", subject, body)) {
                logger.addLog("Отправлено напоминание о вакцинации для [" + std::to_string(a.id) + "] " + a.name);
                a.reminderVaccinationSent = true;
                return true;
            }
        }
    }
    throw AnimalException("животное не найдено");
}

void ShopManager::sendVaccinationReminderAsync(int animalId) {
    for (auto& a : animals) {
        if (a.id == animalId) {
            if (!a.isAlive() || !a.isSold()) {
                throw EmailException("напоминание можно отправить только для проданного животного");
            }
            if (a.reminderVaccinationSent) {
                throw EmailException("Напоминание уже отправлено");
            }
            break;
        }
    }
    if (emailSending.load()) {
        logger.addLog("Отправка уже идёт, подождите...");
        return;
    }
    
    if (emailSending.load()) {
        logger.addLog("Отправка уже идёт, подождите...");
        return;
    }
    emailSending.store(true);
    emailAnimalId = animalId;
    emailResult.store(false);

    std::thread([this, animalId]() {
        bool ok = false;
        try {
            for (auto& a : animals) {
                if (a.id == animalId) {
                    if (!a.isAlive() || !a.isSold() || a.reminderVaccinationSent) break;
                    std::string subject = "Напоминание о вакцинации для " + a.name;
                    std::string body =
                        "<html><body style='font-family: Arial, sans-serif; background:#f4f4f4; padding:20px;'>"
                        "<div style='max-width:600px; margin:auto; background:#ffffff; border-radius:10px; padding:30px; box-shadow:0 2px 10px rgba(0,0,0,0.1);'>"
                        "<h2 style='color:#2a9d8f;'>Зоомагазин \"ЗооМир\"</h2>"
                        "<hr style='border:none; border-top:1px solid #ddd;'/>"
                        "<p>Здравствуйте!</p>"
                        "<p>Напоминаем, что животное <b>" + a.name + "</b> (сер. номер <b>" + std::to_string(a.id) + "</b>) нуждается в вакцинации.</p>"
                        "<p>Пожалуйста, свяжитесь с нами для записи на прививку.</p>"
                        "<p style='color:#888; font-size:12px;'>С уважением,<br/>Зоомагазин \"ЗооМир\"</p>"
                        "</div></body></html>";
                    ok = sendEmail("andrey.masyukevich.07mail.com@mail.ru", subject, body);
                    break;
                }
            }
                } catch (const ShopException&) {
            ok = false;
        } catch (const std::exception&) {
            ok = false;
        } catch (...) {
            ok = false;
        }
        emailResult.store(ok);
        emailSending.store(false);
    }).detach();
}

void ShopManager::processEmailResult() {
    if (!emailSending.load() && emailResult.load()) {
        for (auto& a : animals) {
            if (a.id == emailAnimalId) {
                if (a.isAlive() && a.isSold() && !a.reminderVaccinationSent) {
                    a.reminderVaccinationSent = true;
                    logger.addLog("Отправлено напоминание о вакцинации для [" + std::to_string(a.id) + "] " + a.name);
                }
                break;
            }
        }
        emailResult.store(false);
    }
}

void ShopManager::saveData(const std::string& filename) {
    std::ofstream f(filename);
    if (!f.is_open()) return;

    f << "BALANCE|" << shopBalance << "\n";

    f << "ANIMALS|" << animals.size() << "\n";
    for (const auto& a : animals) {
        f << a.id << "|" << a.supplierId << "|" << a.name << "|"
          << (int)a.species << "|" << (int)a.breed << "|" << (int)a.status << "|"
          << a.currentStatusText << "|" << a.satiety << "|" << a.cageId << "|"
          << a.price << "|" << (a.reminderVaccinationSent ? 1 : 0) << "\n";
    }

    f << "PRODUCTS|" << products.size() << "\n";
    for (const auto& p : products) {
        f << p.id << "|" << p.name << "|" << (int)p.category << "|"
          << (int)p.targetSpecies << "|" << p.stock << "|"
          << p.purchasePrice << "|" << p.price << "\n";
    }

    f << "SUPPLIERS|" << suppliers.size() << "\n";
    for (const auto& s : suppliers) {
        f << s.id << "|" << s.name << "|" << s.contactInfo << "\n";
    }

    f << "CUSTOMERS|" << customers.size() << "\n";
    for (const auto& c : customers) {
        f << c.id << "|" << c.fullName << "|" << c.phone << "\n";
    }

    f << "LOGS|" << logger.logs.size() << "\n";
    for (const auto& log : logger.logs) {
        f << log << "\n";
    }

    f.close();
}

void ShopManager::loadData(const std::string& filename) {
    std::ifstream f(filename);
    if (!f.is_open()) return;

    std::string line;
    while (std::getline(f, line)) {
        std::istringstream iss(line);
        std::string type;
        std::getline(iss, type, '|');

        if (type == "BALANCE") {
            std::string val;
            std::getline(iss, val, '|');
            shopBalance = std::stod(val);
        }
        else if (type == "ANIMALS") {
            std::string countStr;
            std::getline(iss, countStr, '|');
            int count = std::stoi(countStr);
            animals.clear();
            for (int i = 0; i < count; i++) {
                std::getline(f, line);
                std::istringstream ss(line);
                std::string tok, name, statusText;
                int id, supId, sp, br, st, sat, cage, rem;
                double price;
                std::getline(ss, tok, '|'); id = std::stoi(tok);
                std::getline(ss, tok, '|'); supId = std::stoi(tok);
                std::getline(ss, name, '|');
                std::getline(ss, tok, '|'); sp = std::stoi(tok);
                std::getline(ss, tok, '|'); br = std::stoi(tok);
                std::getline(ss, tok, '|'); st = std::stoi(tok);
                std::getline(ss, statusText, '|');
                std::getline(ss, tok, '|'); sat = std::stoi(tok);
                std::getline(ss, tok, '|'); cage = std::stoi(tok);
                std::getline(ss, tok, '|'); price = std::stod(tok);
                std::getline(ss, tok, '|'); rem = std::stoi(tok);
                Animal a(id, supId, name, (AnimalSpecies)sp, (AnimalBreed)br, (AnimalStatus)st, statusText, sat, cage, price);
                a.reminderVaccinationSent = (rem != 0);
                animals.push_back(a);
            }
        }
        else if (type == "PRODUCTS") {
            std::string countStr;
            std::getline(iss, countStr, '|');
            int count = std::stoi(countStr);
            products.clear();
            for (int i = 0; i < count; i++) {
                std::getline(f, line);
                std::istringstream ss(line);
                std::string tok, name;
                int id, cat, target, stock;
                double pPrice, price;
                std::getline(ss, tok, '|'); id = std::stoi(tok);
                std::getline(ss, name, '|');
                std::getline(ss, tok, '|'); cat = std::stoi(tok);
                std::getline(ss, tok, '|'); target = std::stoi(tok);
                std::getline(ss, tok, '|'); stock = std::stoi(tok);
                std::getline(ss, tok, '|'); pPrice = std::stod(tok);
                std::getline(ss, tok, '|'); price = std::stod(tok);
                products.push_back(Product(id, name, (ProductCategory)cat, (AnimalSpecies)target, stock, pPrice, price));
            }
        }
        else if (type == "SUPPLIERS") {
            std::string countStr;
            std::getline(iss, countStr, '|');
            int count = std::stoi(countStr);
            suppliers.clear();
            for (int i = 0; i < count; i++) {
                std::getline(f, line);
                std::istringstream ss(line);
                std::string tok, name, contact;
                int id;
                std::getline(ss, tok, '|'); id = std::stoi(tok);
                std::getline(ss, name, '|');
                std::getline(ss, contact, '|');
                suppliers.push_back(Supplier(id, name, contact));
            }
        }
        else if (type == "CUSTOMERS") {
            std::string countStr;
            std::getline(iss, countStr, '|');
            int count = std::stoi(countStr);
            customers.clear();
            for (int i = 0; i < count; i++) {
                std::getline(f, line);
                std::istringstream ss(line);
                std::string tok, name, phone;
                int id;
                std::getline(ss, tok, '|'); id = std::stoi(tok);
                std::getline(ss, name, '|');
                std::getline(ss, phone, '|');
                customers.push_back(Customer(id, name, phone));
            }
        }
        else if (type == "LOGS") {
            std::string countStr;
            std::getline(iss, countStr, '|');
            int count = std::stoi(countStr);
            logger.logs.clear();
            for (int i = 0; i < count; i++) {
                std::getline(f, line);
                logger.logs.push_back(line);
            }
        }
    }
    f.close();
}

void ShopManager::saveReport(const std::string& filename) {
    std::ofstream f(filename);
    if (!f.is_open()) return;

    f << "===== ОТЧЁТ ЗООМАГАЗИНА =====\n\n";
    f << "Касса: " << shopBalance << " руб.\n";
    f << "Животных: " << animals.size() << "\n";
    f << "Товаров: " << products.size() << "\n";
    f << "Поставщиков: " << suppliers.size() << "\n";
    f << "Покупателей: " << customers.size() << "\n\n";

    f << "----- ЖИВОТНЫЕ -----\n";
    for (const auto& a : animals) {
        f << "[" << a.id << "] " << a.name << " | " << a.currentStatusText
          << " | сытость " << a.satiety << "% | клетка " << a.cageId << "\n";
    }

    f << "\n----- ТОВАРЫ -----\n";
    for (const auto& p : products) {
        f << p.name << " | остаток " << p.stock << " | цена " << p.price << "\n";
    }

    f << "\n----- ЖУРНАЛ ОПЕРАЦИЙ -----\n";
    for (const auto& log : logger.logs) {
        f << log << "\n";
    }

    f.close();
}

void ShopManager::saveLog(const std::string& filename) {
    std::ofstream f(filename);
    if (!f.is_open()) return;

    f << "===== ЖУРНАЛ ОПЕРАЦИЙ ЗООМАГАЗИНА =====\n\n";
    for (const auto& log : logger.logs) {
        f << log << "\n";
    }

    f.close();
}