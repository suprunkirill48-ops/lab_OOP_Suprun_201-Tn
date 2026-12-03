// Lorry.h - похідний клас "Вантажівка"
#pragma once

#include "Car.h"

class Lorry : public Car
{
private:
    double capacity;     // вантажопідйомність кузова (т)
    int brandChanges;    // кількість перепризначень марки

public:
    Lorry(const std::string& brand, int cylinders, double power, double capacity);

    double GetCapacity() const;
    int GetBrandChanges() const;

    // Перевизначений метод перепризначення марки (додатково веде облік змін)
    void SetBrand(const std::string& newBrand) override;

    // Зміна вантажопідйомності
    void ChangeCapacity(double newCapacity);

    // Перевизначене перетворення в рядок
    std::string toString() const override;
};
