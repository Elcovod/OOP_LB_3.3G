#pragma once
#include "Object.h"
#include <string>
#include <iostream>
using namespace std;

class Angle : public Object {
private:
    int grades;    
    int minutes; 

public:
    int getGrades()  const { return grades; }
    int getMinutes() const { return minutes; }
    void setGrades(int g);
    void setMinutes(int m);

    void Init(int grades, int minutes);
    void Display() const;
    void Read();
    string toString() const;

    double toRadians()          const;
    void   normalize();
    void   increase(int deg);
    void   decrease(int deg);
    double getSin()             const;
    bool   compare(const Angle& a) const;

    Angle();
    Angle(int grades, int minutes = 0);
    Angle(const Angle& a);
    ~Angle();

    Angle& operator=(const Angle& a);

    friend ostream& operator<<(ostream& out, const Angle& a);
    friend istream& operator>>(istream& in, Angle& a);

    operator string() const;

    Angle& operator++();
    Angle  operator++(int);
    Angle& operator--();
    Angle  operator--(int);

    bool operator==(const Angle& other) const;
    bool operator< (const Angle& other) const;
    bool operator> (const Angle& other) const;
};