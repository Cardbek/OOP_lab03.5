#include "Polinom.h"
#include <iostream>
#include <sstream>
#include <cmath>
#include <cstdlib>
#include <algorithm>

using namespace std;

void Polinom::normalize() {
    int newSize = size;
    while (newSize > 1 && data[newSize - 1] == 0) {
        newSize--;
    }
    setSize(newSize);
}

Polinom::Polinom() : Array(1, 0.0) {}

// Розмір масиву задається як аргумент конструктора ініціалізації.
Polinom::Polinom(int num_elements) : Array(num_elements, 0.0) {}

// Арифметичні операції
Polinom Polinom::operator+(const Polinom& other) const {
    int newSize = max(size, other.size);
    Polinom res(newSize);
    for (int i = 0; i < newSize; ++i) {
        double a = (i < size) ? data[i] : 0.0;
        double b = (i < other.size) ? other.data[i] : 0.0;
        res[i] = a + b;
    }
    res.normalize();
    return res;
}

Polinom Polinom::operator-(const Polinom& other) const {
    int newSize = max(size, other.size);
    Polinom res(newSize);
    for (int i = 0; i < newSize; ++i) {
        double a = (i < size) ? data[i] : 0.0;
        double b = (i < other.size) ? other.data[i] : 0.0;
        res[i] = a - b;
    }
    res.normalize();
    return res;
}

Polinom Polinom::operator*(const Polinom& other) const {
    int newSize = size + other.size - 1;
    // многочлени до 100-го степеню (контроль переповнення)
    if (newSize > MAX_SIZE) {
        cerr << "\n[Помилка] Множення призведе до перевищення 100-го степеня!" << endl;
        exit(1);
    }
    Polinom res(newSize);
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < other.size; ++j) {
            res[i + j] += data[i] * other.data[j];
        }
    }
    res.normalize();
    return res;
}

Polinom& Polinom::operator+=(const Polinom& other) { *this = *this + other; return *this; }
Polinom& Polinom::operator-=(const Polinom& other) { *this = *this - other; return *this; }
Polinom& Polinom::operator*=(const Polinom& other) { *this = *this * other; return *this; }

// Операції порівняння
bool Polinom::operator==(const Polinom& other) const {
    if (size != other.size) return false;
    for (int i = 0; i < size; ++i) {
        if (data[i] != other.data[i]) return false;
    }
    return true;
}

bool Polinom::operator!=(const Polinom& other) const {
    return !(*this == other);
}

// Обчислення значення поліному для заданого значення х
double Polinom::evaluate(double x) const {
    double res = 0;
    double x_pow = 1;
    // Молодша степінь має менший індекс (нульова степінь – нульовий індекс)
    // Тому ми йдемо від індексу 0 (де x^0) до size-1
    for (int i = 0; i < size; ++i) {
        res += data[i] * x_pow;
        x_pow *= x; // поступово збільшуємо степінь ікса
    }
    return res;
}

// Диференціювання (Похідна)
Polinom Polinom::derivative() const {
    if (size == 1) return Polinom(1);
    Polinom res(size - 1); // Степінь полінома зменшується на 1
    for (int i = 1; i < size; ++i) {
        res[i - 1] = data[i] * i; // Правило похідної: (cx^n)' = c*n*x^(n-1)
    }
    return res;
}

// Інтегрування
Polinom Polinom::integral() const {
    // Контроль щоб інтеграл не вийшов за межі 100-го степеня
    if (size + 1 > MAX_SIZE) {
        cerr << "\n[Помилка] Інтегрування призведе до перевищення 100-го степеня!" << endl;
        exit(1);
    }
    Polinom res(size + 1); // Степінь полінома збільшується на 1
    res[0] = 0; // Константа інтегрування С за замовчуванням = 0
    for (int i = 0; i < size; ++i) {
        res[i + 1] = data[i] / (i + 1.0); // Правило інтеграла: ? cx^n dx = (c/(n+1)) * x^(n+1)
    }
    return res;
}

string Polinom::toString() const {
    stringstream ss;
    bool isEmpty = true;
    for (int i = size - 1; i >= 0; --i) {
        if (data[i] != 0 || size == 1) {
            if (!isEmpty && data[i] > 0) ss << " + ";
            if (!isEmpty && data[i] < 0) ss << " - ";
            if (isEmpty && data[i] < 0) ss << "-";

            double val = abs(data[i]);
            if (val != 1 || i == 0) ss << val;

            if (i > 0) ss << "x";
            if (i > 1) ss << "^" << i;
            isEmpty = false;
        }
    }
    if (isEmpty) return "0";
    return ss.str();
}