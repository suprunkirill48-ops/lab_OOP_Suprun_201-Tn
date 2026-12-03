// Lorry.cpp - реалізація похідного класу Lorry
#include "Lorry.h"
#include <sstream>
#include <stdexcept>

using namespace std;

Lorry::Lorry(const string& brand, int cylinders, double power, double capacity)
    : Car(brand, cylinders, power), capacity(capacity), brandChanges(0)
{
    if (capacity <= 0)
        throw invalid_argument("вантажопідйомність повинна бути додатною");
}

double Lorry::GetCapacity() const { return capacity; }
int Lorry::GetBrandChanges() const { return brandChanges; }

void Lorry::SetBrand(const string& newBrand)
{
    Car::SetBrand(newBrand); // перевірка та зміна марки в базовому класі
    brandChanges++;
}

void Lorry::ChangeCapacity(double newCapacity)
{
    if (newCapacity <= 0)
        throw invalid_argument("вантажопідйомність повинна бути додатною");
    capacity = newCapacity;
}

string Lorry::toString() const
{
    ostringstream os;
    os << "Вантажівка: марка = " << GetBrand()
       << ", циліндрів = " << GetCylinders()
       << ", потужність = " << GetPower() << " к.с."
       << ", вантажопідйомність = " << capacity << " т"
       << ", перепризначень марки = " << brandChanges;
    return os.str();
}
