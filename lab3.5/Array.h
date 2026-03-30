#ifndef ARRAY_H
#define ARRAY_H

#include <iostream>
#include <string>

class Array {
public:
    // Максимальний розмір масиву
    static const int MAX_SIZE = 101;

protected:
    double data[MAX_SIZE];
    int size;

    // Метод перевірки індексу
    void rangeCheck(int index) const;

public:
    // Конструктор
    Array(int s = 1, double def_val = 0.0);

    // Гетери
    int getSize() const;
    double getElement(int index) const;

    // Сетери
    void setSize(int s);
    void setElement(int index, double val);

    // Перевантаження індексування
    double& operator[](int index);
    const double& operator[](int index) const;

    // Перетворення до рядка
    virtual std::string toString() const;
    operator std::string() const;

    // Операції вводу/виводу
    friend std::ostream& operator<<(std::ostream& os, const Array& arr);
    friend std::istream& operator>>(std::istream& is, Array& arr);
};

#endif 