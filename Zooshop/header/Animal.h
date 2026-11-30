#pragma once
#include <string>
#include <vector>
#include "Vaccination.h"
#include "Enums.h"

struct StatusRecord {
    std::string date;
    std::string status;
};

class Animal {
public:
    int id;
    int supplierId;
    std::string name;
    AnimalSpecies species;
    AnimalStatus status;
    std::string currentStatusText;
    int satiety;
    std::vector<StatusRecord> history;
    std::vector<Vaccination> vaccinations;
    
    double price; 
    Animal(int aId, int supId, std::string n, AnimalSpecies s, AnimalStatus st, std::string statusText, int sat, double p);
    void addStatus(const std::string& date, const std::string& statusText);
    void addVaccination(const std::string& name, const std::string& date);
    void feed();
    void play();
    void setStatus(AnimalStatus newStatus, std::string text);
    bool isAlive();
    bool isSold();
};