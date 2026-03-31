#pragma once
#include "Angle.h"

class Triangle : public Angle {
private:
    double a, b, c;  
    Angle  B, C;    

public:
    double getA_side()  const { return a; }
    double getB_side()  const { return b; }
    double getC_side()  const { return c; }
    void   setA_side(double val);
    void   setB_side(double val);
    void   setC_side(double val);

    Angle  getAngleB()              const { return B; }
    Angle  getAngleC()              const { return C; }
    void   setAngleB(const Angle& angle) { B = angle; }
    void   setAngleC(const Angle& angle) { C = angle; }

    void   Init(double a, double b, double c,
        int Ag, int Am, int Bg, int Bm, int Cg, int Cm);
    void   Display() const;
    void   Read();
    string toString() const;

    double area()      const;
    double perimeter() const;
    void   heights()   const;
    string getType()   const;

    Triangle();
    Triangle(double a, double b, double c,
        int Ag = 0, int Am = 0,
        int Bg = 0, int Bm = 0,
        int Cg = 0, int Cm = 0);
    Triangle(const Triangle& t);
    ~Triangle();

    Triangle& operator=(const Triangle& t);

    friend ostream& operator<<(ostream& out, const Triangle& t);
    friend istream& operator>>(istream& in, Triangle& t);

    operator string() const;

    Triangle& operator++();
    Triangle  operator++(int);
    Triangle& operator--();
    Triangle  operator--(int);
};