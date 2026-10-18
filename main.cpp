#include <iostream>
#include "instrument.h"
#include <clocale>

int main() {
    setlocale(LC_ALL, ".UTF8"); 
    std::cout << "Тест базового класса instrument\n";
    return 0;
} 