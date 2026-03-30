#ifndef POLINOM_H
#define POLINOM_H

#include "Array.h"

// Наслідування від базового класу, MAX_SIZE = 101 для многочленів до 100-го степеня + 0 індекс
class Polinom : public Array {
private:
    void normalize(); // Відкидання старших нульових коефіцієнтів

public:
    Polinom();

    //  Розмір масиву задається як аргумент конструктора ініціалізації
    Polinom(int num_elements);

    // Реалізувати арифметичні операції
    Polinom operator+(const Polinom& other) const; // Додавання
    Polinom operator-(const Polinom& other) const; // Віднімання
    Polinom operator*(const Polinom& other) const; // Множення

    // Додаткові арифметичні операції з присвоюванням (+=, -=, *=)
    Polinom& operator+=(const Polinom& other);
    Polinom& operator-=(const Polinom& other);
    Polinom& operator*=(const Polinom& other);

    // операції порівняння
    bool operator==(const Polinom& other) const; // Дорівнює
    bool operator!=(const Polinom& other) const; // Не дорівнює

    // обчислення значення поліному для заданого значення х
    double evaluate(double x) const;

    // диференціювання
    Polinom derivative() const;

    // інтегрування
    Polinom integral() const;

    std::string toString() const override;
};

#endif 