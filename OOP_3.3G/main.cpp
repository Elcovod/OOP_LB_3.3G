#include <windows.h>
#include <iostream>
#include "Triangle.h"

using namespace std;

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    cout << "============================================================" << endl;
    cout << "   Лабораторна робота 3.3G. Варіант 7." << endl;
    cout << "   Object ← Angle ← Triangle   (лічильник об'єктів)" << endl;
    cout << "============================================================" << endl << endl;

    cout << "Лічильник на старті: " << Object::Count() << endl << endl;

    // 1. Демонстрація Angle : public Object
    cout << "=== Клас Angle (нащадок Object) ===" << endl;

    {
        Angle a1;                           // count = 1
        cout << "Після Angle a1:      count = " << Object::Count() << endl;

        Angle a2(45, 30);                   // count = 2
        cout << "Після Angle a2:      count = " << Object::Count() << endl;

        Angle a3(a2);                       // count = 3
        cout << "Після Angle a3(a2):  count = " << Object::Count() << endl;

        cout << "a1 = " << a1 << endl;
        cout << "a2 = " << a2 << endl;
        cout << "a3 = " << a3 << endl;

        cout << "sin(a2) = " << a2.getSin() << endl;
        cout << "a2 у радіанах: " << a2.toRadians() << endl;

        ++a2;
        cout << "++a2 → " << a2 << endl;
        a2--;
        cout << "a2-- → " << a2 << endl;

    } // a1, a2, a3 виходять зі scope → count знижується
    cout << "Після виходу зі scope Angle: count = " << Object::Count() << endl << endl;

    // 2. Демонстрація Triangle : public Angle : public Object
    cout << "=== Клас Triangle (Object←Angle←Triangle) ===" << endl;

    {
        Triangle t1;
        cout << "Після Triangle t1:         count = " << Object::Count()
            << " (очікується 3)" << endl;

        Triangle t2(3.0, 4.0, 5.0, 37, 0, 53, 0, 90, 0);
        cout << "Після Triangle t2:         count = " << Object::Count()
            << " (очікується 6)" << endl;

        Triangle t3(5.0, 5.0, 5.0, 60, 0, 60, 0, 60, 0);
        cout << "Після Triangle t3:         count = " << Object::Count()
            << " (очікується 9)" << endl;

        Triangle t4(t2);    // copy constructor
        cout << "Після Triangle t4(t2):     count = " << Object::Count()
            << " (очікується 12)" << endl;

        Triangle t5;
        t5 = t3;            // operator= (без зміни лічильника)
        cout << "Після t5 = t3 (assign):    count = " << Object::Count()
            << " (12, assign не змінює count)" << endl;

        cout << t2;
        cout << t3;

        cout << "Площа t2:      " << t2.area() << endl;
        cout << "Периметр t2:   " << t2.perimeter() << endl;
        cout << "Висоти t2:" << endl; t2.heights();
        cout << "Вид t2: " << t2.getType() << endl;
        cout << "Вид t3: " << t3.getType() << endl;

        cout << "Кут A t2: " << t2.getGrades() << "°" << endl;
        cout << "sin кута A: " << t2.getSin() << endl;

        ++t2;
        cout << "Після ++t2: кут A = " << t2.getGrades() << "°" << endl;
        t2--;
        cout << "Після t2--: кут A = " << t2.getGrades() << "°" << endl;

        cout << endl;

        cout << "--- Масив Triangle[3] ---" << endl;
        Triangle arr[3] = {
            Triangle(3.0, 4.0, 5.0, 37, 0, 53, 0, 90, 0),
            Triangle(5.0, 5.0, 5.0, 60, 0, 60, 0, 60, 0),
            Triangle(5.0, 5.0, 8.0, 80, 0, 80, 0, 20, 0)
        };
        cout << "Після масиву arr[3]:       count = " << Object::Count()
            << " (очікується " << (Object::Count()) << ")" << endl;
        for (int i = 0; i < 3; i++)
            cout << arr[i];

        cout << endl;
        cout << "Triangle::Count()  = " << Triangle::Count() << endl;
        cout << "Angle::Count()     = " << Angle::Count() << endl;
        cout << "Object::Count()    = " << Object::Count() << endl;
        // Всі три дають однакове значення: Count() — статичний метод Object,
        // успадкований обома нащадками

    } // виходять t1..t5, arr → count → 0
    cout << "Після виходу зі scope: count = " << Object::Count()
        << " (очікується 0)" << endl << endl;

    // 3. Розміри класів
    cout << "=== Розміри класів ===" << endl;
    cout << "sizeof(Object)   = " << sizeof(Object) << " байт" << endl;
    cout << "sizeof(Angle)    = " << sizeof(Angle) << " байт" << endl;
    cout << "sizeof(Triangle) = " << sizeof(Triangle) << " байт" << endl;

#pragma pack(push, 1)
    struct AnglePacked { int grades; int minutes; };
    struct TrianglePacked { double a, b, c; int Ag, Am, Bg, Bm, Cg, Cm; };
#pragma pack(pop)
    struct AngleNormal { int grades; int minutes; };
    struct TriangleNormal { double a, b, c; int Ag, Am, Bg, Bm, Cg, Cm; };

    cout << "  struct AngleNormal    (без pack): " << sizeof(AngleNormal) << " байт" << endl;
    cout << "  struct AnglePacked    (pack 1):   " << sizeof(AnglePacked) << " байт" << endl;
    cout << "  struct TriangleNormal (без pack): " << sizeof(TriangleNormal) << " байт" << endl;
    cout << "  struct TrianglePacked (pack 1):   " << sizeof(TrianglePacked) << " байт" << endl;

    return 0;
}