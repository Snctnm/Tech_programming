#include "Drum.h"
#include "Exceptions.h"
#include "Input.h"
#include "Keeper.h"
#include "StringInstrument.h"
#include "Wind.h"

#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

#ifdef _WIN32
#include <clocale>
#include <windows.h>
#endif

namespace {
    void showMenu() {
        std::cout << "\nОркестр" << '\n'
                  << "1. Добавить инструмент\n"
                  << "2. Показать все инструменты\n"
                  << "3. Показать один инструмент\n"
                  << "4. Изменить инструмент\n"
                  << "5. Удалить инструмент\n"
                  << "6. Сохранить keeper в файл\n"
                  << "7. Восстановить keeper из файла\n"
                  << "0. Выход\n";
    }

    void addInstrument(Keeper& keeper) {
        std::cout << "\nВыберите категорию инструмента:\n"
                  << "1. Ударные\n"
                  << "2. Струнные\n"
                  << "3. Духовые\n";
        const int category = Input::readInt("Ваш выбор: ", 1);
        if (category > 3) {
            throw ValidationException("Категория должна быть в диапазоне от 1 до 3");
        }

        if (category == 1) {
            const std::string type = Input::readNonEmptyString("Тип ударного инструмента: ");
            const std::string name = Input::readNonEmptyString("Название: ");
            const double cost = Input::readDouble("Стоимость: ", 0.0);
            const int quantity = Input::readInt("Количество единиц в оркестре: ", 0);
            const std::string owner = Input::readNonEmptyString("ФИО владельца: ");

            Drum instrument(type, name, cost, quantity, owner);
            keeper.add(instrument);
        } else if (category == 2) {
            const std::string name = Input::readNonEmptyString("Название: ");
            const std::string owner = Input::readNonEmptyString("ФИО владельца: ");
            const std::string manufacturer = Input::readNonEmptyString("Наименование производителя: ");
            const double cost = Input::readDouble("Стоимость: ", 0.0);
            const int quantity = Input::readInt("Количество единиц в оркестре: ", 0);
            const std::string description = Input::readNonEmptyString("Краткое текстовое описание: ");

            StringInstrument instrument(name, owner, manufacturer, cost, quantity, description);
            keeper.add(instrument);
        } else {
            const std::string name = Input::readNonEmptyString("Название: ");
            const std::string manufacturer = Input::readNonEmptyString("Наименование производителя: ");
            const double cost = Input::readDouble("Стоимость: ", 0.0);
            const std::string owner = Input::readNonEmptyString("ФИО владельца: ");
            const int quantity = Input::readInt("Количество единиц в оркестре: ", 0);
            const std::string defects = Input::readNonEmptyString(
                "Какие дефекты присутствуют (если дефектов нет, укажите это): ");

            Wind instrument(name, manufacturer, cost, owner, quantity, defects);
            keeper.add(instrument);
        }
    }

    std::size_t askIndex(const Keeper& keeper) {
        if (keeper.empty()) {
            throw ValidationException("Список инструментов пуст. Сначала добавьте объект.");
        }
        std::cout << "В Keeper зарегистрировано объектов: " << keeper.getSize() << ".\n";
        const int number = Input::readInt("Введите номер инструмента: ", 1);
        if (static_cast<std::size_t>(number) > keeper.getSize()) {
            throw std::out_of_range("Инструмента с таким номером нет в списке.");
        }
        return static_cast<std::size_t>(number - 1);
    }

    void showOne(const Keeper& keeper) {
        const std::size_t index = askIndex(keeper);
        std::cout << "\nИнструмент №" << (index + 1) << '\n'
                  << "-----------------------------------------------\n"
                  << keeper[index];
    }

    void editInstrument(Keeper& keeper) {
        const std::size_t index = askIndex(keeper);
        std::cout << "Текущие данные:\n" << keeper[index] << '\n';
        keeper[index].edit();
        std::cout << "Данные успешно изменены:\n" << keeper[index];
    }

    void deleteInstrument(Keeper& keeper) {
        const std::size_t index = askIndex(keeper);
        std::cout << "Будет удалён следующий объект:\n" << keeper[index];
        keeper.remove(index);
    }

    void saveKeeper(const Keeper& keeper) {
        const std::string filename = Input::readNonEmptyString("Введите имя файла для сохранения: ");
        keeper.saveToFile(filename);
    }

    void loadKeeper(Keeper& keeper) {
        const std::string filename = Input::readNonEmptyString("Введите имя файла для восстановления: ");
        keeper.loadFromFile(filename);
    }
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    std::setlocale(LC_ALL, ".UTF-8");
#endif

    Keeper keeper;
    bool running = true;

    std::cout << "Программа оркестра.\n";

    while (running) {
        try {
            showMenu();
            const int choice = Input::readInt("Выберите пункт меню: ", 0);

            switch (choice) {
                case 0:
                    running = false;
                    std::cout << "Завершение работы программы.\n";
                    break;
                case 1:
                    addInstrument(keeper);
                    break;
                case 2:
                    std::cout << keeper;
                    break;
                case 3:
                    showOne(keeper);
                    break;
                case 4:
                    editInstrument(keeper);
                    break;
                case 5:
                    deleteInstrument(keeper);
                    break;
                case 6:
                    saveKeeper(keeper);
                    break;
                case 7:
                    loadKeeper(keeper);
                    break;
                default:
                    std::cout << "Такого пункта меню нет. Выберите значение от 0 до 7\n";
                    break;
            }
        } catch (const InputException& error) {
            std::cout << "[ВВОД] " << error.what() << '\n';
            running = false;
        } catch (const std::exception& error) {
            std::cout << "[ИСКЛЮЧЕНИЕ] " << error.what() << '\n';
        }
    }

    return 0;
}
