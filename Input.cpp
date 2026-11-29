#include "Input.h"
#include "Exceptions.h"

#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

namespace Input {
    std::string readLine(const std::string& prompt) {
        std::cout << prompt;
        std::string value;
        if (!std::getline(std::cin, value)) {
            throw InputException("Поток ввода закрыт. Работа программы будет завершена.");
        }
        return value;
    }

    std::string readNonEmptyString(const std::string& prompt) {
        while (true) {
            const std::string value = readLine(prompt);
            if (value.find_first_not_of(" \t\r\n") != std::string::npos) {
                return value;
            }
            std::cout << "Ошибка: поле не может быть пустым. Повторите ввод.\n";
        }
    }

    int readInt(const std::string& prompt, int minValue) {
        while (true) {
            const std::string line = readLine(prompt);
            std::istringstream stream(line);
            int value = 0;
            char extra = '\0';

            if ((stream >> value) && !(stream >> extra) && value >= minValue) {
                return value;
            }

            std::cout << "Ошибка: введите целое число не меньше " << minValue << ".\n";
        }
    }

    double readDouble(const std::string& prompt, double minValue) {
        while (true) {
            const std::string line = readLine(prompt);
            std::istringstream stream(line);
            double value = 0.0;
            char extra = '\0';

            if ((stream >> value) && !(stream >> extra) && std::isfinite(value) && value >= minValue) {
                return value;
            }

            std::cout << "Ошибка: введите число, не меньшее " << minValue
                      << ", без дополнительных символов.\n";
        }
    }
}
