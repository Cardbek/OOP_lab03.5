#include "pch.h"
#include "CppUnitTest.h"
#include "../lab3.5/Array.h"
#include "../lab3.5/Polinom.h"
#include "../lab3.5/Array.cpp"
#include "../lab3.5/Polinom.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace PolinomTests
{
    TEST_CLASS(PolinomTests)
    {
    public:

        TEST_METHOD(TestConstructorAndInitialization)
        {
            //  поліном 2-го степеня: 3x^2 + 2x + 1
            Polinom p(3);
            p[0] = 1;
            p[1] = 2;
            p[2] = 3;

            Assert::AreEqual(3, p.getSize());
            Assert::AreEqual(1.0, p[0]);
            Assert::AreEqual(2.0, p[1]);
            Assert::AreEqual(3.0, p[2]);
        }

        TEST_METHOD(TestAddition)
        {
            Polinom p1(2); // 2x + 1
            p1[0] = 1; p1[1] = 2;

            Polinom p2(2); // 3x + 4
            p2[0] = 4; p2[1] = 3;

            Polinom sum = p1 + p2; // Очікуємо: 5x + 5

            Assert::AreEqual(5.0, sum[0]);
            Assert::AreEqual(5.0, sum[1]);
        }

        TEST_METHOD(TestSubtraction)
        {
            Polinom p1(3); // 3x^2 + 5x + 2
            p1[0] = 2; p1[1] = 5; p1[2] = 3;

            Polinom p2(2); // 2x + 1
            p2[0] = 1; p2[1] = 2;

            Polinom diff = p1 - p2; // Очікуємо: 3x^2 + 3x + 1

            Assert::AreEqual(1.0, diff[0]);
            Assert::AreEqual(3.0, diff[1]);
            Assert::AreEqual(3.0, diff[2]);
        }

        TEST_METHOD(TestMultiplication)
        {
            Polinom p1(2); // x + 1
            p1[0] = 1; p1[1] = 1;

            Polinom p2(2); // x - 1
            p2[0] = -1; p2[1] = 1;

            Polinom mult = p1 * p2; // Очікуємо: x^2 - 1 (тобто -1 + 0x + 1x^2)

            Assert::AreEqual(-1.0, mult[0]);
            Assert::AreEqual(0.0, mult[1]);
            Assert::AreEqual(1.0, mult[2]);
        }

        TEST_METHOD(TestEvaluate)
        {
            Polinom p(3); // 2x^2 + 3x + 1
            p[0] = 1; p[1] = 3; p[2] = 2;

            // Обчислюємо при x = 2: 2*(2^2) + 3*2 + 1 = 8 + 6 + 1 = 15
            double result = p.evaluate(2.0);

            // Третій параметр (0.0001) - це допустима похибка для порівняння double
            Assert::AreEqual(15.0, result, 0.0001);
        }

        TEST_METHOD(TestDerivative)
        {
            Polinom p(4); // 4x^3 + 3x^2 + 2x + 1
            p[0] = 1; p[1] = 2; p[2] = 3; p[3] = 4;

            Polinom der = p.derivative(); // Очікуємо: 12x^2 + 6x + 2

            Assert::AreEqual(2.0, der[0]);
            Assert::AreEqual(6.0, der[1]);
            Assert::AreEqual(12.0, der[2]);
            Assert::AreEqual(3, der.getSize()); // Степінь має зменшитись
        }

        TEST_METHOD(TestIntegral)
        {
            Polinom p(2); // 2x + 4
            p[0] = 4; p[1] = 2;

            Polinom integ = p.integral(); // Очікуємо: x^2 + 4x + 0

            Assert::AreEqual(0.0, integ[0]); // Константа С = 0 за нашою логікою
            Assert::AreEqual(4.0, integ[1]);
            Assert::AreEqual(1.0, integ[2]);
            Assert::AreEqual(3, integ.getSize()); // Степінь має збільшитись
        }

        TEST_METHOD(TestEqualityOperators)
        {
            Polinom p1(2);
            p1[0] = 1; p1[1] = 2;

            Polinom p2(2);
            p2[0] = 1; p2[1] = 2;

            Polinom p3(2);
            p3[0] = 5; p3[1] = 2;

            Assert::IsTrue(p1 == p2);   // Мають бути рівні
            Assert::IsFalse(p1 == p3);  // Не рівні
            Assert::IsTrue(p1 != p3);   // Оператор != має працювати
        }
    };
}