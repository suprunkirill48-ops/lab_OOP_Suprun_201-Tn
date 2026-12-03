// Car.h - базовий клас "Машина"
#pragma once

#include <string>

class Car
{
private:
    std::string brand;   // торговельна марка
    int cylinders;       // число циліндрів
    double power;        // потужність (к.с.)

public:
    // Конструктор з перевіркою коректності параметрів
    Car(const std::string& brand, int cylinders, double power);

    // Віртуальний деструктор (потрібен для коректного видалення через вказівник на базовий клас)
    virtual ~Car();

    // Доступ до полів
    std::string GetBrand() const;
    int GetCylinders() const;
    double GetPower() const;

    // Перепризначення марки (віртуальний метод - може бути перевизначений у похідному класі)
    virtual void SetBrand(const std::string& newBrand);

    // Зміна потужності
    void ChangePower(double newPower);

    // Перетворення в рядок (віртуальний метод)
    virtual std::string toString() const;

    // Виведення на екран
    void Display() const;
};
