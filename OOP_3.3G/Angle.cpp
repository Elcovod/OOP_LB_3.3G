#include "Angle.h"
#include <sstream>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void Angle::setGrades(int g) {
    if (g < 0)   g = 0;
    if (g > 360) g = 360;
    grades = g;
}

void Angle::setMinutes(int m) {
    if (m < 0)  m = 0;
    if (m > 59) m = 59;
    minutes = m;
}

void Angle::Init(int g, int m) {
    setGrades(g);
    setMinutes(m);
}

void Angle::Display() const {
    cout << "Кут: " << grades << "° " << minutes << "'" << endl;
}

void Angle::Read() {
    int g, m;
    cout << "  Градуси (0..360): "; cin >> g;
    cout << "  Хвилини (0..59):  "; cin >> m;
    Init(g, m);
}

string Angle::toString() const {
    return operator string();
}

double Angle::toRadians() const {
    double deg = grades + minutes / 60.0;
    return deg * M_PI / 180.0;
}

void Angle::normalize() {
    int total = grades * 60 + minutes;
    const int fullCircle = 360 * 60;
    total = ((total % fullCircle) + fullCircle) % fullCircle;
    grades = total / 60;
    minutes = total % 60;
}

void Angle::increase(int deg) {
    int total = grades * 60 + minutes + deg * 60;
    const int fullCircle = 360 * 60;
    total = ((total % fullCircle) + fullCircle) % fullCircle;
    grades = total / 60;
    minutes = total % 60;
}

void Angle::decrease(int deg) {
    increase(-deg);
}

double Angle::getSin() const {
    return sin(toRadians());
}

bool Angle::compare(const Angle& a) const {
    return grades == a.grades && minutes == a.minutes;
}

Angle::Angle()
    : Object(), grades(0), minutes(0)
    // Object() → count++
{
}

Angle::Angle(int g, int m)
    : Object(), grades(0), minutes(0)
{
    setGrades(g);
    setMinutes(m);
}

Angle::Angle(const Angle& a)
    : Object(a), grades(a.grades), minutes(a.minutes)
    // Object(a) → copy-constructor Object → count++
{
}

Angle::~Angle() {
    // ~Object() буде викликано автоматично → count--
}

// ----- Оператори -----

Angle& Angle::operator=(const Angle& a) {
    // operator= НЕ змінює лічильник (об'єкт вже існує)
    grades = a.grades;
    minutes = a.minutes;
    return *this;
}

ostream& operator<<(ostream& out, const Angle& a) {
    out << string(a);
    return out;
}

istream& operator>>(istream& in, Angle& a) {
    int g, m;
    cout << "  Градуси: "; in >> g;
    cout << "  Хвилини: "; in >> m;
    a.Init(g, m);
    return in;
}

Angle::operator string() const {
    stringstream ss;
    ss << grades << "° " << minutes << "'";
    return ss.str();
}

Angle& Angle::operator++() {
    increase(1);
    return *this;
}

Angle Angle::operator++(int) {
    Angle tmp(*this);   // tmp → count++
    increase(1);
    return tmp;         // при виході тимчасового → count--
}

Angle& Angle::operator--() {
    decrease(1);
    return *this;
}

Angle Angle::operator--(int) {
    Angle tmp(*this);
    decrease(1);
    return tmp;
}

bool Angle::operator==(const Angle& other) const {
    return compare(other);
}

bool Angle::operator<(const Angle& other) const {
    return (grades * 60 + minutes) < (other.grades * 60 + other.minutes);
}

bool Angle::operator>(const Angle& other) const {
    return (grades * 60 + minutes) > (other.grades * 60 + other.minutes);
}