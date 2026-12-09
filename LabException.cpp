#include "LabException.h"

#include <iostream>

LabException::LabException()
    : std::runtime_error("Неизвестная ошибка") {
    std::cout << "Вызван конструктор без параметров LabException\n";
}

LabException::LabException(const std::string& message)
    : std::runtime_error(message) {
    std::cout << "Создано исключение: " << message << '\n';
}

LabException::LabException(const LabException& other)
    : std::runtime_error(other) {
    std::cout << "Вызван конструктор копирования LabException\n";
}

LabException::~LabException() {
    std::cout << "Объект LabException уничтожен\n";
}
