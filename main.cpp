#include "LabException.h"
#include "ROUTE.h"
#include "RouteList.h"
#include "TextProcessor.h"

#include <iostream>
#include <sstream>
#include <string>

namespace {

int readInteger(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            throw LabException("Ввод завершён или произошла ошибка чтения с клавиатуры");
        }

        std::istringstream lineStream(line);
        int value = 0;
        char extraCharacter = '\0';
        if ((lineStream >> value) && !(lineStream >> extraCharacter)) {
            return value;
        }

        std::cout << "Ошибка: введите целое число\n";
    }
}

int readPositiveInteger(const std::string& prompt) {
    while (true) {
        const int value = readInteger(prompt);
        if (value > 0) {
            return value;
        }
        std::cout << "Значение должно быть положительным\n";
    }
}

std::string readNonEmptyLine(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string value;
        if (!std::getline(std::cin, value)) {
            throw LabException("Не удалось прочитать строку с клавиатуры");
        }
        if (!value.empty()) {
            return value;
        }
        std::cout << "Строка не должна быть пустой\n";
    }
}

void showMenu() {
    std::cout << "\nМЕНЮ ЛАБОРАТОРНОЙ РАБОТЫ № 2\n"
              << "1. Показать все маршруты\n"
              << "2. Добавить маршрут на выбранную позицию\n"
              << "3. Редактировать маршрут\n"
              << "4. Удалить маршрут\n"
              << "5. Найти маршрут по номеру\n"
              << "6. Обработать английский текст из файла\n"
              << "0. Выход\n";
}

void showRoutes(const RouteList& routes) {
    if (routes.getSize() == 0) {
        std::cout << "Список маршрутов пуст\n";
        return;
    }

    std::cout << "\nСписок маршрутов:\n";
    for (int i = 0; i < routes.getSize(); ++i) {
        std::cout << i + 1 << ". " << routes[i] << '\n';
    }
}

void addRoute(RouteList& routes) {
    std::cout << "Текущая длина списка: " << routes.getSize() << ".\n";
    const int position = readInteger(
        "На какую позицию добавить маршрут (от 1 до " +
        std::to_string(routes.getSize() + 1) + ")? ");

    ROUTE newRoute;
    std::cin >> newRoute;
    if (!std::cin) {
        throw LabException("Не удалось считать данные маршрута");
    }

    routes.addAt(newRoute, position);
    std::cout << "После добавления список автоматически упорядочен по номерам\n";
}

void editRoute(RouteList& routes) {
    if (routes.getSize() == 0) {
        std::cout << "Редактировать нечего: список пуст\n";
        return;
    }

    showRoutes(routes);
    const int position = readInteger("Введите позицию маршрута для редактирования: ");
    ROUTE updatedRoute(routes[position - 1]);

    std::cout << "Что изменить?\n"
              << "1. Начальный пункт\n"
              << "2. Конечный пункт\n"
              << "3. Номер маршрута\n";
    const int field = readInteger("Ваш выбор: ");

    if (field == 1) {
        updatedRoute.setStartPoint(readNonEmptyLine("Введите новый начальный пункт: "));
    } else if (field == 2) {
        updatedRoute.setEndPoint(readNonEmptyLine("Введите новый конечный пункт: "));
    } else if (field == 3) {
        updatedRoute.setRouteNumber(readPositiveInteger("Введите новый номер маршрута: "));
    } else {
        throw LabException("Нет такого поля для редактирования.");
    }

    routes[position - 1] = updatedRoute;
    routes.sortByNumber();
    std::cout << "Изменения сохранены. Список повторно отсортирован.\n";
}

void deleteRoute(RouteList& routes) {
    if (routes.getSize() == 0) {
        std::cout << "Удалять нечего: список пуст.\n";
        return;
    }

    showRoutes(routes);
    const int position = readInteger("Введите позицию маршрута для удаления: ");
    routes.removeAt(position);
}

void searchRoute(const RouteList& routes) {
    const int requestedNumber = readPositiveInteger("Введите номер маршрута для поиска: ");
    bool found = false;

    for (int i = 0; i < routes.getSize(); ++i) {
        if (routes[i].getRouteNumber() == requestedNumber) {
            std::cout << routes[i] << '\n';
            found = true;
        }
    }

    if (!found) {
        std::cout << "Маршрут с номером " << requestedNumber << " не найден\n";
    }
}

void processText() {
    const std::string fileName = readNonEmptyLine(
        "Введите путь к файлу: ");
    TextProcessor processor(fileName);
    processor.processFile();
}

} // namespace

int main() {
    try {
        std::cout << "Лабораторная работа № 2. Вариант 10\n";
        const int initialCapacity = readPositiveInteger(
            "Введите начальную ёмкость динамического списка маршрутов: ");
        RouteList routes(initialCapacity);

        bool isRunning = true;
        while (isRunning) {
            showMenu();
            try {
                const int choice = readInteger("Выберите пункт меню: ");

                switch (choice) {
                    case 1:
                        showRoutes(routes);
                        break;
                    case 2:
                        addRoute(routes);
                        break;
                    case 3:
                        editRoute(routes);
                        break;
                    case 4:
                        deleteRoute(routes);
                        break;
                    case 5:
                        searchRoute(routes);
                        break;
                    case 6:
                        processText();
                        break;
                    case 0:
                        isRunning = false;
                        std::cout << "Завершение программы.\n";
                        break;
                    default:
                        std::cout << "Такого пункта меню нет. Повторите ввод\n";
                        break;
                }
            } catch (const LabException& exception) {
                std::cout << "Ошибка: " << exception.what() << '\n';
            } catch (const std::exception& exception) {
                std::cout << "Непредвиденная ошибка: " << exception.what() << '\n';
            }
        }
    } catch (const LabException& exception) {
        std::cerr << "Ошибка: " << exception.what() << '\n';
        return 1;
    } catch (const std::exception& exception) {
        std::cerr << "Системная ошибка: " << exception.what() << '\n';
        return 1;
    }

    return 0;
}
