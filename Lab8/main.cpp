// main.cpp - Лабораторна робота №8: спадкування в C++
// Варіант 1: базовий клас Car (машина) і похідний клас Lorry (вантажівка)
#define NOMINMAX
#include <iostream>
#include <string>
#include <stdexcept>
#include <windows.h>
#include "Car.h"
#include "Lorry.h"

using namespace std;

// Функція отримує й повертає об'єкт БАЗОВОГО класу:
// збільшує потужність машини на задану кількість відсотків.
// Параметр - посилання на Car, тому замість нього можна передати й Lorry (принцип підстановки).
// Результат повертається за значенням як Car (для Lorry зберігається лише базова частина).
Car increasePower(const Car& car, double percent)
{
    Car result(car);
    result.ChangePower(car.GetPower() * (1 + percent / 100));
    return result;
}

// Функція отримує й повертає посилання на об'єкт базового класу.
// Якщо передано Lorry, виклик SetBrand() віртуальний - виконується Lorry::SetBrand().
Car& renameCar(Car& car, const string& brand)
{
    car.SetBrand(brand);
    return car;
}

int main()
{
    // Кодування консолі UTF-8 (щоб коректно відображалась кирилиця)
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    try
    {
        cout << "=== Створення об'єктів ===\n";
        Car car("Toyota", 4, 150);
        Lorry lorry("MAN", 6, 400, 12.5);
        car.Display();
        lorry.Display();

        cout << "\n=== Методи класів ===\n";
        car.SetBrand("Honda");        // перепризначення марки (Car)
        car.ChangePower(180);         // зміна потужності (Car)
        lorry.SetBrand("Volvo");      // перепризначення марки (перевизначений метод Lorry)
        lorry.ChangePower(450);       // успадкований метод
        lorry.ChangeCapacity(15);     // зміна вантажопідйомності (Lorry)
        car.Display();
        lorry.Display();

        cout << "\n=== Принцип підстановки ===\n";

        // 1. Функція очікує Car, але приймає і Car, і Lorry
        Car c1 = increasePower(car, 10);
        Car c2 = increasePower(lorry, 10);
        cout << "increasePower(car, 10):   " << c1.toString() << endl;
        cout << "increasePower(lorry, 10): " << c2.toString() << endl;
        cout << "(результат має тип Car, тому поля Lorry не зберігаються)\n";

        // 2. Функція повертає посилання на базовий клас; виклик віртуальний
        cout << "\nrenameCar(lorry, \"Scania\"):\n  ";
        renameCar(lorry, "Scania").Display();

        // 3. Вказівники на базовий клас вказують на об'єкти обох класів
        cout << "\nМасив вказівників Car*:\n";
        Car* fleet[] = { &car, &lorry };
        for (Car* item : fleet)
        {
            cout << "  ";
            item->Display();
        }
        fleet[1]->SetBrand("DAF"); // викликається Lorry::SetBrand()
        cout << "Після fleet[1]->SetBrand(\"DAF\"):\n  ";
        fleet[1]->Display();
    }
    catch (const exception& e)
    {
        cout << "Помилка: " << e.what() << endl;
    }

    // Некоректні параметри конструкторів
    cout << "\n=== Перевірка параметрів ===\n";
    try
    {
        Car bad("", 4, 100);
    }
    catch (const invalid_argument& e)
    {
        cout << "Car: " << e.what() << endl;
    }
    try
    {
        Lorry bad("MAN", 6, 400, -5);
    }
    catch (const invalid_argument& e)
    {
        cout << "Lorry: " << e.what() << endl;
    }

    cout << "\nНатисніть Enter для завершення...";
    cin.get();
    return 0;
}
