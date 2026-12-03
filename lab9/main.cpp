// main.cpp - Лабораторна робота №9: віртуальні функції
// Варіант 1: ієрархія Base -> DerA, DerB -> DerAB (множинне успадкування)
#define NOMINMAX
#include <iostream>
#include <windows.h>

using namespace std;

// Базовий клас
class Base
{
public:
    virtual void myname() { cout << "This is class Base" << endl; }

    // Віртуальний деструктор: потрібен для коректного видалення
    // об'єктів похідних класів через покажчик на Base
    virtual ~Base() {}
};

// Похідні класи. Успадкування віртуальне (virtual public), щоб у класі DerAB
// був лише один підоб'єкт Base (інакше перетворення DerAB* -> Base* неоднозначне).
class DerA : virtual public Base
{
public:
    void myname() override { cout << "This is class DerA" << endl; }
};

class DerB : virtual public Base
{
public:
    void myname() override { cout << "This is class DerB" << endl; }
};

// Множинне успадкування
class DerAB : public DerA, public DerB
{
public:
    void myname() override { cout << "This is class DerAB" << endl; }
};

int main()
{
    // Кодування консолі UTF-8 (щоб коректно відображалась кирилиця)
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    // 1. По одному об'єкту кожного класу, виклик myname() через об'єкт
    cout << "=== Виклик myname() через об'єкти ===\n";
    Base b;
    DerA a;
    DerB bb;
    DerAB ab;

    cout << "Base:  ";  b.myname();
    cout << "DerA:  ";  a.myname();
    cout << "DerB:  ";  bb.myname();
    cout << "DerAB: ";  ab.myname();

    // 2. Масив із 4 покажчиків на базовий клас, динамічні об'єкти
    cout << "\n=== Виклик myname() через масив покажчиків Base* ===\n";
    Base* arr[4];
    arr[0] = new Base;
    arr[1] = new DerA;
    arr[2] = new DerB;
    arr[3] = new DerAB;

    for (int i = 0; i < 4; i++)
    {
        cout << "arr[" << i << "]->myname(): ";
        arr[i]->myname();   // динамічне зв'язування: викликається версія класу реального об'єкта
    }

    // Звільнення пам'яті (завдяки віртуальному деструктору - коректно)
    for (int i = 0; i < 4; i++)
    {
        delete arr[i];
    }

    // 3. Явний виклик версій функції (віртуальний механізм не використовується)
    cout << "\n=== Явний виклик версій для об'єкта DerAB ===\n";
    cout << "ab.DerA::myname(): ";  ab.DerA::myname();
    cout << "ab.DerB::myname(): ";  ab.DerB::myname();
    cout << "ab.Base::myname(): ";  ab.Base::myname();

    cout << "\nНатисніть Enter для завершення...";
    cin.get();
    return 0;
}
