#include "Triangle.h"
#include <sstream>
#include <cmath>

void Triangle::setA_side(double val) { if (val > 0) a = val; }
void Triangle::setB_side(double val) { if (val > 0) b = val; }
void Triangle::setC_side(double val) { if (val > 0) c = val; }

void Triangle::Init(double _a, double _b, double _c,
    int Ag, int Am, int Bg, int Bm, int Cg, int Cm) {
    setA_side(_a);
    setB_side(_b);
    setC_side(_c);
    // Ініціалізуємо кут A через базовий клас Angle
    Angle::setGrades(Ag);
    Angle::setMinutes(Am);
    B.Init(Bg, Bm);
    C.Init(Cg, Cm);
}

void Triangle::Display() const {
    cout << string(*this);
}

void Triangle::Read() {
    cout << "  Сторона a: "; cin >> a;
    cout << "  Сторона b: "; cin >> b;
    cout << "  Сторона c: "; cin >> c;
    cout << "  Кут A:" << endl;
    Angle::Read();
    cout << "  Кут B:" << endl; cin >> B;
    cout << "  Кут C:" << endl; cin >> C;
}

string Triangle::toString() const {
    return operator string();
}

double Triangle::area() const {
    double p = (a + b + c) / 2.0;
    double sq = p * (p - a) * (p - b) * (p - c);
    return (sq > 0) ? sqrt(sq) : 0.0;
}

double Triangle::perimeter() const {
    return a + b + c;
}

void Triangle::heights() const {
    double s = area();
    if (s == 0.0) {
        cout << "  Некоректний трикутник (площа = 0)" << endl;
        return;
    }
    cout << "  ha = " << (2.0 * s / a) << endl;
    cout << "  hb = " << (2.0 * s / b) << endl;
    cout << "  hc = " << (2.0 * s / c) << endl;
}

string Triangle::getType() const {
    const double eps = 1e-9;
    bool ab = fabs(a - b) < eps;
    bool bc = fabs(b - c) < eps;
    bool ac = fabs(a - c) < eps;

    if (ab && bc) return "Рівносторонній";
    if (ab || bc || ac) return "Рівнобедрений";

    if ((Angle::getGrades() == 90 && Angle::getMinutes() == 0) ||
        (B.getGrades() == 90 && B.getMinutes() == 0) ||
        (C.getGrades() == 90 && C.getMinutes() == 0))
        return "Прямокутний";

    return "Різносторонній";
}

// При кожному конструкторі ланцюжок: Object() → Angle() → Triangle()
// Кожна ланка збільшує лічильник Object::count (через Object()).
// Але Triangle має 2 поля типу Angle (B і C) → ще +2 до лічильника.
// Тобто один Triangle = 3 об'єкти (сам + B + C).

Triangle::Triangle()
    : Angle(), a(0), b(0), c(0), B(), C()
{
}

Triangle::Triangle(double _a, double _b, double _c,
    int Ag, int Am, int Bg, int Bm, int Cg, int Cm)
    : Angle(Ag, Am), a(_a), b(_b), c(_c), B(Bg, Bm), C(Cg, Cm)
{
}

Triangle::Triangle(const Triangle& t)
    : Angle(t), a(t.a), b(t.b), c(t.c), B(t.B), C(t.C)
{
}

Triangle::~Triangle() {
    // ~Angle() → ~Object() викличуться автоматично для Angle-частини
    // ~Angle() також для B і C (поля-члени)
}

Triangle& Triangle::operator=(const Triangle& t) {
    Angle::operator=(t);
    a = t.a; b = t.b; c = t.c;
    B = t.B; C = t.C;
    return *this;
}

ostream& operator<<(ostream& out, const Triangle& t) {
    out << string(t);
    return out;
}

istream& operator>>(istream& in, Triangle& t) {
    cout << "  Сторона a: "; in >> t.a;
    cout << "  Сторона b: "; in >> t.b;
    cout << "  Сторона c: "; in >> t.c;
    int g, m;
    cout << "  Кут A (градуси): "; in >> g;
    cout << "  Кут A (хвилини): "; in >> m;
    t.setGrades(g);
    t.setMinutes(m);
    in >> t.B;
    in >> t.C;
    return in;
}

Triangle::operator string() const {
    stringstream ss;
    ss << "\nТрикутник (Object←Angle←Triangle):\n";
    ss << "  Сторони: a=" << a << "  b=" << b << "  c=" << c << "\n";
    ss << "  Кут A = " << Angle::operator string() << "\n";
    ss << "  Кут B = " << string(B) << "\n";
    ss << "  Кут C = " << string(C) << "\n";
    ss << "  Площа = " << area() << "\n";
    ss << "  Периметр = " << perimeter() << "\n";
    ss << "  Вид: " << getType() << "\n";
    return ss.str();
}

Triangle& Triangle::operator++() {
    Angle::operator++();
    return *this;
}

Triangle Triangle::operator++(int) {
    Triangle tmp(*this);
    Angle::operator++(0);
    return tmp;
}

Triangle& Triangle::operator--() {
    Angle::operator--();
    return *this;
}

Triangle Triangle::operator--(int) {
    Triangle tmp(*this);
    Angle::operator--(0);
    return tmp;
}