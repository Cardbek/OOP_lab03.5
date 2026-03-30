#include <iostream>
#include "Polinom.h"
#include <Windows.h>
using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    cout << "--- Створення об'єктів та масивів об'єктів ---" << endl;
    Polinom p1(3);
    p1[0] = 1; p1[1] = 2; p1[2] = 3;

    Polinom p2(2);
    p2[0] = 5; p2[1] = -1;

    Polinom arr[2];
    arr[0] = p1;
    arr[1] = p2;

    cout << "P1(x) = " << p1 << endl;
    cout << "P2(x) = " << p2 << endl;
    cout << "Масив поліномів: " << arr[0] << "  ТА  " << arr[1] << endl;

    cout << "\n--- Арифметичні операції ---" << endl;
    Polinom sum = p1 + p2;
    cout << "P1 + P2 = " << sum << endl;

    Polinom diff = p1 - p2;
    cout << "P1 - P2 = " << diff << endl;

    Polinom mult = p1 * p2;
    cout << "P1 * P2 = " << mult << endl;

    cout << "\n--- Операції присвоювання (+=) ---" << endl;
    Polinom p3 = p1;
    p3 += p2;
    cout << "P3 (копія P1) += P2: " << p3 << endl;

    cout << "\n--- Обчислення, Похідна, Інтеграл ---" << endl;
    double x = 2.0;
    cout << "P1(" << x << ") = " << p1.evaluate(x) << endl;
    cout << "Похідна від P1: P1'(x) = " << p1.derivative() << endl;
    cout << "Інтеграл від P1: ?P1(x)dx = " << p1.integral() << " (де C=0)" << endl;

    cout << "\n--- Порівняння ---" << endl;
    cout << "P1 == P2 : " << (p1 == p2 ? "Так" : "Ні") << endl;

    cout << "\n--- Ввід з клавіатури ---" << endl;
    Polinom p_input(2);
    cin >> p_input;
    cout << "Ви ввели поліном: " << p_input << endl;

    cout << "\n--- Демонстрація контролю помилок ---" << endl;
    cout << "Спроба звернутися до p1[10]..." << endl;
    p1.setElement(10, 5.0);

    return 0;
}