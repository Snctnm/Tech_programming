#include "Wind.h"

#include "Diagnostics.h"
#include "Exceptions.h"
#include "Input.h"

#include <iomanip>
#include <iostream>
#include <istream>
#include <ostream>

Wind::Wind()
    : Base(),
      manufacturer_("Не указан"),
      defects_("Дефекты не указаны") {
    logLifecycle("Wind", "вызван конструктор без параметров");
}

Wind::Wind(const std::string& name,
           const std::string& manufacturer,
           double cost,
           const std::string& owner,
           int quantity,
           const std::string& defects)
    : Base(name, owner, cost, quantity),
      manufacturer_("Не указан"),
      defects_("Дефекты не указаны") {
    setManufacturer(manufacturer);
    setDefects(defects);
    logLifecycle("Wind", "вызван конструктор с параметрами");
}

Wind::Wind(const Wind& other)
    : Base(other),
      manufacturer_(other.manufacturer_),
      defects_(other.defects_) {
    logLifecycle("Wind", "вызван конструктор копирования");
}

Wind::~Wind() {
    logLifecycle("Wind", "вызван деструктор");
}

Wind& Wind::operator=(const Wind& other) {
    if (this != &other) {
        Base::operator=(other);
        manufacturer_ = other.manufacturer_;
        defects_ = other.defects_;
    }
    std::cout << "Выполнено присваивание объекта Wind.\n";
    return *this;
}

const std::string& Wind::getManufacturer() const {
    return manufacturer_;
}

const std::string& Wind::getDefects() const {
    return defects_;
}

void Wind::setManufacturer(const std::string& manufacturer) {
    if (manufacturer.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw ValidationException("Наименование производителя не может быть пустым.");
    }
    manufacturer_ = manufacturer;
}

void Wind::setDefects(const std::string& defects) {
    if (defects.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw ValidationException("Описание дефектов не может быть пустым. При отсутствии дефектов укажите это явно.");
    }
    defects_ = defects;
}

std::string Wind::getKind() const {
    return "Духовые";
}

Base* Wind::clone() const {
    return new Wind(*this);
}

void Wind::print(std::ostream& out) const {
    out << "Категория: духовые инструменты\n"
        << "Название: " << getName() << '\n'
        << "Производитель: " << manufacturer_ << '\n'
        << "Стоимость: " << std::fixed << std::setprecision(2) << getCost() << '\n'
        << "ФИО владельца: " << getOwner() << '\n'
        << "Количество единиц в оркестре: " << getQuantity() << '\n'
        << "Дефекты: " << defects_ << '\n';
}

void Wind::edit() {
    std::cout << "Редактирование духового инструмента\n";
    Base::edit();
    setManufacturer(Input::readNonEmptyString("Новое наименование производителя: "));
    setDefects(Input::readNonEmptyString("Новое описание дефектов: "));
}

void Wind::save(std::ostream& out) const {
    out << "WIND "
        << std::quoted(getName()) << ' '
        << std::quoted(manufacturer_) << ' '
        << std::setprecision(17) << getCost() << ' '
        << std::quoted(getOwner()) << ' '
        << getQuantity() << ' '
        << std::quoted(defects_) << '\n';
}

Wind* Wind::loadFromStream(std::istream& in) {
    std::string name;
    std::string manufacturer;
    std::string owner;
    std::string defects;
    double cost = 0.0;
    int quantity = 0;

    if (!(in >> std::quoted(name)
             >> std::quoted(manufacturer)
             >> cost
             >> std::quoted(owner)
             >> quantity
             >> std::quoted(defects))) {
        throw FileException("Не удалось прочитать запись о духовом инструменте");
    }

    return new Wind(name, manufacturer, cost, owner, quantity, defects);
}
