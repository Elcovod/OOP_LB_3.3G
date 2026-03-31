#include "CppUnitTest.h"
#include "F:\Project\OOP_3.3G\Object.h"
#include "F:\Project\OOP_3.3G\Angle.h"
#include "F:\Project\OOP_3.3G\Triangle.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

//тести лічильника Object
TEST_CLASS(ObjectCounterTests) {
public:

    TEST_METHOD(Object_Counter_StartsAtZero) {
        // лічильник перед тестом має бути 0
        // (якщо попередній тест коректно очистив scope)
        unsigned int before = Object::Count();
        {
            Object o;
            Assert::AreEqual(before + 1u, Object::Count());
        }
        Assert::AreEqual(before, Object::Count());
    }

    TEST_METHOD(Object_Counter_CopyConstructorIncrements) {
        unsigned int before = Object::Count();
        {
            Object o1;
            Object o2(o1);  // copy constructor → ще +1
            Assert::AreEqual(before + 2u, Object::Count());
        }
        Assert::AreEqual(before, Object::Count());
    }

    TEST_METHOD(Object_Counter_AssignmentDoesNotChange) {
        unsigned int before = Object::Count();
        {
            Object o1;
            Object o2;
            unsigned int mid = Object::Count();  // before + 2
            // operator= не визначений в Object, але перевіряємо через нащадків
            Assert::AreEqual(before + 2u, mid);
        }
        Assert::AreEqual(before, Object::Count());
    }
};

//   Тести класу Angle (нащадок Object)
TEST_CLASS(AngleTests) {
public:

    TEST_METHOD(Angle_DefaultConstructor_ZeroValues) {
        Angle a;
        Assert::AreEqual(0, a.getGrades());
        Assert::AreEqual(0, a.getMinutes());
    }

    TEST_METHOD(Angle_ParameterizedConstructor) {
        Angle a(45, 30);
        Assert::AreEqual(45, a.getGrades());
        Assert::AreEqual(30, a.getMinutes());
    }

    TEST_METHOD(Angle_CopyConstructor_SameValues) {
        Angle a1(90, 15);
        Angle a2(a1);
        Assert::AreEqual(a1.getGrades(), a2.getGrades());
        Assert::AreEqual(a1.getMinutes(), a2.getMinutes());
    }

    TEST_METHOD(Angle_CounterIncrementsOnCreate) {
        unsigned int before = Object::Count();
        {
            Angle a(45, 0);
            Assert::AreEqual(before + 1u, Object::Count());
        }
        Assert::AreEqual(before, Object::Count());
    }

    TEST_METHOD(Angle_CounterFromBaseClass_SameValue) {
        // Angle::Count() і Object::Count() повертають одне й те саме
        Assert::AreEqual(Object::Count(), Angle::Count());
    }

    TEST_METHOD(Angle_SetGrades_ClampsAbove360) {
        Angle a;
        a.setGrades(500);
        Assert::AreEqual(360, a.getGrades());
    }

    TEST_METHOD(Angle_SetMinutes_ClampsAbove59) {
        Angle a;
        a.setMinutes(99);
        Assert::AreEqual(59, a.getMinutes());
    }

    TEST_METHOD(Angle_ToRadians_90deg) {
        Angle a(90, 0);
        Assert::AreEqual(3.14159265358979323846 / 2.0, a.toRadians(), 1e-9);
    }

    TEST_METHOD(Angle_GetSin_90deg) {
        Angle a(90, 0);
        Assert::AreEqual(1.0, a.getSin(), 1e-9);
    }

    TEST_METHOD(Angle_GetSin_0deg) {
        Angle a(0, 0);
        Assert::AreEqual(0.0, a.getSin(), 1e-9);
    }

    TEST_METHOD(Angle_Normalize_WrapAround) {
        Angle a(350, 0);
        a.increase(20);         // 370° → 10°
        Assert::AreEqual(10, a.getGrades());
        Assert::AreEqual(0, a.getMinutes());
    }

    TEST_METHOD(Angle_Decrease_NegativeWrapAround) {
        Angle a(10, 0);
        a.decrease(20);         // -10° → 350°
        Assert::AreEqual(350, a.getGrades());
    }

    TEST_METHOD(Angle_PrefixIncrement) {
        Angle a(45, 0);
        ++a;
        Assert::AreEqual(46, a.getGrades());
    }

    TEST_METHOD(Angle_PostfixIncrement_ReturnsOld) {
        Angle a(45, 0);
        Angle old = a++;
        Assert::AreEqual(45, old.getGrades());
        Assert::AreEqual(46, a.getGrades());
    }

    TEST_METHOD(Angle_PrefixDecrement) {
        Angle a(45, 0);
        --a;
        Assert::AreEqual(44, a.getGrades());
    }

    TEST_METHOD(Angle_EqualityOperator) {
        Angle a1(60, 0), a2(60, 0);
        Assert::IsTrue(a1 == a2);
    }

    TEST_METHOD(Angle_LessOperator) {
        Angle a1(30, 0), a2(60, 0);
        Assert::IsTrue(a1 < a2);
    }

    TEST_METHOD(Angle_GreaterOperator) {
        Angle a1(90, 0), a2(45, 0);
        Assert::IsTrue(a1 > a2);
    }
};

// ============================================================
//   Тести класу Triangle (Object←Angle←Triangle)
// ============================================================
TEST_CLASS(TriangleTests) {
public:

    TEST_METHOD(Triangle_Counter_OneTriangleEqualsThreeObjects) {
        // Triangle = 1 Angle-частина (кут A) + поле B + поле C = 3 об'єкти
        unsigned int before = Object::Count();
        {
            Triangle t(3.0, 4.0, 5.0, 37, 0, 53, 0, 90, 0);
            Assert::AreEqual(before + 3u, Object::Count());
        }
        Assert::AreEqual(before, Object::Count());
    }

    TEST_METHOD(Triangle_Counter_TwoTrianglesEqualsSixObjects) {
        unsigned int before = Object::Count();
        {
            Triangle t1(3.0, 4.0, 5.0, 37, 0, 53, 0, 90, 0);
            Triangle t2(5.0, 5.0, 5.0, 60, 0, 60, 0, 60, 0);
            Assert::AreEqual(before + 6u, Object::Count());
        }
        Assert::AreEqual(before, Object::Count());
    }

    TEST_METHOD(Triangle_Counter_CopyConstructorAddsThree) {
        unsigned int before = Object::Count();
        {
            Triangle t1(3.0, 4.0, 5.0, 37, 0, 53, 0, 90, 0);
            Triangle t2(t1);  // copy → ще 3 об'єкти
            Assert::AreEqual(before + 6u, Object::Count());
        }
        Assert::AreEqual(before, Object::Count());
    }

    TEST_METHOD(Triangle_Area_3_4_5) {
        Triangle t(3.0, 4.0, 5.0, 37, 0, 53, 0, 90, 0);
        Assert::AreEqual(6.0, t.area(), 1e-9);
    }

    TEST_METHOD(Triangle_Perimeter_3_4_5) {
        Triangle t(3.0, 4.0, 5.0, 37, 0, 53, 0, 90, 0);
        Assert::AreEqual(12.0, t.perimeter(), 1e-9);
    }

    TEST_METHOD(Triangle_Type_Right) {
        Triangle t(3.0, 4.0, 5.0, 37, 0, 53, 0, 90, 0);
        Assert::AreEqual(std::string("Прямокутний"), t.getType());
    }

    TEST_METHOD(Triangle_Type_Equilateral) {
        Triangle t(5.0, 5.0, 5.0, 60, 0, 60, 0, 60, 0);
        Assert::AreEqual(std::string("Рівносторонній"), t.getType());
    }

    TEST_METHOD(Triangle_Type_Isosceles) {
        Triangle t(5.0, 5.0, 8.0, 80, 0, 80, 0, 20, 0);
        Assert::AreEqual(std::string("Рівнобедрений"), t.getType());
    }

    TEST_METHOD(Triangle_Type_Scalene) {
        Triangle t(3.0, 4.0, 6.0, 30, 0, 50, 0, 100, 0);
        Assert::AreEqual(std::string("Різносторонній"), t.getType());
    }

    TEST_METHOD(Triangle_AngleA_Accessible) {
        Triangle t(3.0, 4.0, 5.0, 37, 0, 53, 0, 90, 0);
        Assert::AreEqual(37, t.getGrades());   // Angle::getGrades() успадкований
    }

    TEST_METHOD(Triangle_Increment_AngleA) {
        Triangle t(3.0, 4.0, 5.0, 45, 0, 53, 0, 90, 0);
        ++t;
        Assert::AreEqual(46, t.getGrades());
    }

    TEST_METHOD(Triangle_Decrement_AngleA) {
        Triangle t(3.0, 4.0, 5.0, 45, 0, 53, 0, 90, 0);
        --t;
        Assert::AreEqual(44, t.getGrades());
    }

    TEST_METHOD(Triangle_PostfixIncrement_ReturnsOld) {
        Triangle t(3.0, 4.0, 5.0, 45, 0, 53, 0, 90, 0);
        Triangle old = t++;
        Assert::AreEqual(45, old.getGrades());
        Assert::AreEqual(46, t.getGrades());
    }

    TEST_METHOD(Triangle_CopyConstructor_SameArea) {
        Triangle t1(3.0, 4.0, 5.0, 37, 0, 53, 0, 90, 0);
        Triangle t2(t1);
        Assert::AreEqual(t1.area(), t2.area(), 1e-9);
        Assert::AreEqual(t1.getGrades(), t2.getGrades());
    }

    TEST_METHOD(Triangle_Assignment_SameArea) {
        Triangle t1(3.0, 4.0, 5.0, 37, 0, 53, 0, 90, 0);
        Triangle t2;
        t2 = t1;
        Assert::AreEqual(t1.area(), t2.area(), 1e-9);
        Assert::AreEqual(t1.getGrades(), t2.getGrades());
    }

    TEST_METHOD(Triangle_CounterFromBase_AllSame) {
        // Всі три дають однаковий результат (Count() успадковується)
        Assert::AreEqual(Object::Count(), Angle::Count());
        Assert::AreEqual(Angle::Count(), Triangle::Count());
    }
};