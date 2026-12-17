#include <iostream>
#include "List.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    List list;
    int n;

    std::cout << "Введите количество узлов (0–1000): ";
    if (!(std::cin >> n) || n < 0 || n > 1000) {
        std::cout << "Ошибка: введите целое число от 0 до 1000.\n";
        return 1;
    }

    if (n > 0)
        std::cout << "Введите элементы списка: ";

    for (int i = 0; i < n; ++i) {
        int value;
        if (!(std::cin >> value)) {
            std::cout << "Ошибка: элементы должны быть целыми числами.\n";
            return 1;
        }
        list.append(value);
    }

    std::cout << "Исходный список: ";
    list.print();

    list.reverse();

    std::cout << "Обратный список: ";
    list.print();
    return 0;
}
