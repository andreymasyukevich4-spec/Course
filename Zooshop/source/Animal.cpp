#include "Animal.h"

Animal::Animal(int aId, int supId, std::string n, AnimalSpecies s, AnimalBreed b, AnimalStatus st, std::string statusText, int sat, int cage, double p) 
    : id(aId), supplierId(supId), name(n), species(s), breed(b), status(st), currentStatusText(statusText), satiety(sat), cageId(cage), price(p) {
    history.push_back({"Сегодня", "00:00:00", statusText});
}

void Animal::addStatus(const std::string& date, const std::string& time, const std::string& statusText) {
    currentStatusText = statusText;
    history.push_back({date, time, statusText});
}

void Animal::addVaccination(const std::string& name, const std::string& date) {
    vaccinations.push_back(Vaccination(name, date));
}

void Animal::feed() {
    if (!isAlive()) return;
    satiety += 20;
    if (satiety > 100) satiety = 100;
}

void Animal::play() {
    if (!isAlive()) return;
    satiety -= 15;
    if (satiety < 0) satiety = 0;
}

void Animal::setStatus(AnimalStatus newStatus, std::string text) {
    status = newStatus;
    currentStatusText = text;
}

bool Animal::isAlive() const { return status != AnimalStatus::Dead; }
bool Animal::isSold() const { return status == AnimalStatus::Sold; }