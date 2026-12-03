// Car.cpp - реалізація базового класу Car
#include "Car.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

Car::Car(const string& brand, int cylinders, double power)
    : brand(brand), cylinders(cylinders), power(power)
{
    if (brand.empty())
        throw invalid_argument("марка не може бути порожньою");
    if (cylinders <= 0)
        throw invalid_argument("число циліндрів повинне бути додатним");
    if (power <= 0)
        throw invalid_argument("потужність повинна бути додатною");
}

Car::~Car()
{
}

string Car::GetBrand() const { return brand; }
int Car::GetCylinders() const { return cylinders; }
double Car::GetPower() const { return power; }

void Car::SetBrand(const string& newBrand)
{
    if (newBrand.empty())
        throw invalid_argument("марка не може бути порожньою");
    brand = newBrand;
}

void Car::ChangePower(double newPower)
{
    if (newPower <= 0)
        throw invalid_argument("потужність повинна бути додатною");
    power = newPower;
}

string Car::toString() const
{
    ostringstream os;
    os << "Машина: марка = " << brand
       << ", циліндрів = " << cylinders
       << ", потужність = " << power << " к.с.";
    return os.str();
}

void Car::Display() const
{
    cout << toString() << endl;
}
