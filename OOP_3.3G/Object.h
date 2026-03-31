#pragma once

//Реалізує статичний лічильник кількості живих об'єктів.
//Конструктор: count++, Деструктор: count--

class Object {
    static unsigned int count;  // статичне поле – лічильник (одне на весь клас)

public:
    static unsigned int Count() { return count; }

    Object() { count++; }
    ~Object() { count--; }

    // конструктор копіювання теж збільшує лічильник
    Object(const Object&) { count++; }
};