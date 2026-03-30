#include "Array.h"
#include <iostream>
#include <sstream>
#include <cstdlib>

using namespace std;

void Array::rangeCheck(int index) const {
    if (index < 0 || index >= size) {
        cerr << "\n[Помилка] Індекс " << index << " виходить за межі діапазону (0 - " << size - 1 << ")!" << endl;
        exit(1);
    }
}

Array::Array(int s, double def_val) {
    setSize(s);
    for (int i = 0; i < size; ++i) {
        data[i] = def_val;
    }
}

int Array::getSize() const { return size; }

double Array::getElement(int index) const {
    rangeCheck(index);
    return data[index];
}

void Array::setSize(int s) {
    if (s <= 0 || s > MAX_SIZE) {
        cerr << "\n[Помилка] Неприпустимий розмір масиву: " << s << ". Допустимо: 1 - " << MAX_SIZE << endl;
        exit(1);
    }
    size = s;
}

void Array::setElement(int index, double val) {
    rangeCheck(index);
    data[index] = val;
}

double& Array::operator[](int index) {
    rangeCheck(index);
    return data[index];
}

const double& Array::operator[](int index) const {
    rangeCheck(index);
    return data[index];
}

string Array::toString() const {
    stringstream ss;
    ss << "[";
    for (int i = 0; i < size; ++i) {
        ss << data[i];
        if (i < size - 1) ss << ", ";
    }
    ss << "]";
    return ss.str();
}

Array::operator string() const {
    return toString();
}

ostream& operator<<(ostream& os, const Array& arr) {
    os << arr.toString();
    return os;
}

istream& operator>>(istream& is, Array& arr) {
    cout << "Введіть " << arr.size << " елементів (від молодшого індексу до старшого): \n";
    for (int i = 0; i < arr.size; ++i) {
        cout << "Елемент [" << i << "]: ";
        double val;
        is >> val;
        arr.setElement(i, val);
    }
    return is;
}