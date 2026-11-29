#include "StringInstrument.h"

#include "Diagnostics.h"
#include "Exceptions.h"
#include "Input.h"

#include <iomanip>
#include <iostream>
#include <istream>
#include <ostream>

StringInstrument::StringInstrument()
    : Base(),
      manufacturer_("Не указан"),
      description_("Описание отсутствует") {
    logLifecycle("StringInstrument", "вызван конструктор без параметров");
}

StringInstrument::StringInstrument(const std::string& name,
                                   const std::string& owner,
                                   const std::string& manufacturer,
                                   double cost,
                                   int quantity,
                                   const std::string& description)
    : Base(name, owner, cost, quantity),
      manufacturer_("Не указан"),
      description_("Описание отсутствует") {
    setManufacturer(manufacturer);
    setDescription(description);
    logLifecycle("StringInstrument", "вызван конструктор с параметрами");
}

StringInstrument::StringInstrument(const StringInstrument& other)
    : Base(other),
      manufacturer_(other.manufacturer_),
      description_(other.description_) {
    logLifecycle("StringInstrument", "вызван конструктор копирования");
}

StringInstrument::~StringInstrument() {
    logLifecycle("StringInstrument", "вызван деструктор");
}

StringInstrument& StringInstrument::operator=(const StringInstrument& other) {
    if (this != &other) {
        Base::operator=(other);
        manufacturer_ = other.manufacturer_;
        description_ = other.description_;
    }
    std::cout << "Выполнено присваивание объекта StringInstrument.\n";
    return *this;
}

const std::string& StringInstrument::getManufacturer() const {
    return manufacturer_;
}

const std::string& StringInstrument::getDescription() const {
    return description_;
}

void StringInstrument::setManufacturer(const std::string& manufacturer) {
    if (manufacturer.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw ValidationException("Наименование производителя не может быть пустым");
    }
    manufacturer_ = manufacturer;
}

void StringInstrument::setDescription(const std::string& description) {
    if (description.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw ValidationException("Описание струнного инструмента не может быть пустым");
    }
    description_ = description;
}

std::string StringInstrument::getKind() const {
    return "Струнные";
}

Base* StringInstrument::clone() const {
    return new StringInstrument(*this);
}

void StringInstrument::print(std::ostream& out) const {
    out << "Категория: струнные инструменты\n"
        << "Название: " << getName() << '\n'
        << "ФИО владельца: " << getOwner() << '\n'
        << "Производитель: " << manufacturer_ << '\n'
        << "Стоимость: " << std::fixed << std::setprecision(2) << getCost() << '\n'
        << "Количество единиц в оркестре: " << getQuantity() << '\n'
        << "Описание: " << description_ << '\n';
}

void StringInstrument::edit() {
    std::cout << "Редактирование струнного инструмента\n";
    Base::edit();
    setManufacturer(Input::readNonEmptyString("Новое наименование производителя: "));
    setDescription(Input::readNonEmptyString("Новое краткое описание: "));
}

void StringInstrument::save(std::ostream& out) const {
    out << "STRING "
        << std::quoted(getName()) << ' '
        << std::quoted(getOwner()) << ' '
        << std::quoted(manufacturer_) << ' '
        << std::setprecision(17) << getCost() << ' '
        << getQuantity() << ' '
        << std::quoted(description_) << '\n';
}

StringInstrument* StringInstrument::loadFromStream(std::istream& in) {
    std::string name;
    std::string owner;
    std::string manufacturer;
    std::string description;
    double cost = 0.0;
    int quantity = 0;

    if (!(in >> std::quoted(name)
             >> std::quoted(owner)
             >> std::quoted(manufacturer)
             >> cost
             >> quantity
             >> std::quoted(description))) {
        throw FileException("Не удалось прочитать запись о струнном инструменте");
    }

    return new StringInstrument(name, owner, manufacturer, cost, quantity, description);
}
