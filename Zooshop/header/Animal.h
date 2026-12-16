#pragma once
#include <string>
#include <vector>
#include "Vaccination.h"
#include "Enums.h"

struct StatusRecord {
    std::string date;
    std::string time;
    std::string status;
};

class Animal {
public:
    int id;
    int supplierId;
    std::string name;
    AnimalSpecies species;
    AnimalBreed breed; 
    AnimalStatus status;
    std::string currentStatusText;
    int satiety;
    int cageId;
    double price;
    std::vector<StatusRecord> history;
    std::vector<Vaccination> vaccinations;
    bool reminderVaccinationSent = false;
    bool reminderFoodSent = false;

    Animal(int aId, int supId, std::string n, AnimalSpecies s, AnimalBreed b, AnimalStatus st, std::string statusText, int sat, int cage, double p);
    void addStatus(const std::string& date, const std::string& time, const std::string& statusText);
    void addVaccination(const std::string& name, const std::string& date);
    void feed();
    void play();
    void setStatus(AnimalStatus newStatus, std::string text);
    bool isAlive() const;
    bool isSold() const;
};