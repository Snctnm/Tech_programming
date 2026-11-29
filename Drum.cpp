#include "Drum.h"

#include "Diagnostics.h"
#include "Exceptions.h"
#include "Input.h"

#include <iomanip>
#include <iostream>
#include <istream>
#include <ostream>

Drum::Drum()
    : Base(), drumType_("Не указан") {
    logLifecycle("Drum", "вызван конструктор без параметров");
}

Drum::Drum(const std::string& drumType,
           const std::string& name,
           double cost,
           int quantity,
           const std::string& owner)
    : Base(name, owner, cost, quantity), drumType_("Не указан") {
    setDrumType(drumType);
    logLifecycle("Drum", "вызван конструктор с параметрами");
}

Drum::Drum(const Drum& other)
    : Base(other), drumType_(other.drumType_) {
    logLifecycle("Drum", "вызван конструктор копирования");
}

Drum::~Drum() {
    logLifecycle("Drum", "вызван деструктор");
}

Drum& Drum::operator=(const Drum& other) {
    if (this != &other) {
        Base::operator=(other);
        drumType_ = other.drumType_;
    }
    std::cout << "Выполнено присваивание объекта Drum\n";
    return *this;
}

const std::string& Drum::getDrumType() const {
    return drumType_;
}

void Drum::setDrumType(const std::string& drumType) {
    if (drumType.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw ValidationException("Тип ударного инструмента не может быть пустым");
    }
    drumType_ = drumType;
}

std::string Drum::getKind() const {
    return "Ударные";
}

Base* Drum::clone() const {
    return new Drum(*this);
}

void Drum::print(std::ostream& out) const {
    out << "Категория: ударные инструменты\n"
        << "Тип: " << drumType_ << '\n'
        << "Название: " << getName() << '\n'
        << "Стоимость: " << std::fixed << std::setprecision(2) << getCost() << '\n'
        << "Количество единиц в оркестре: " << getQuantity() << '\n'
        << "ФИО владельца: " << getOwner() << '\n';
}

void Drum::edit() {
    std::cout << "Редактирование ударного инструмента\n";
    Base::edit();
    setDrumType(Input::readNonEmptyString("Новый тип инструмента: "));
}

void Drum::save(std::ostream& out) const {
    out << "DRUM "
        << std::quoted(getName()) << ' '
        << std::quoted(getOwner()) << ' '
        << std::setprecision(17) << getCost() << ' '
        << getQuantity() << ' '
        << std::quoted(drumType_) << '\n';
}

Drum* Drum::loadFromStream(std::istream& in) {
    std::string name;
    std::string owner;
    std::string drumType;
    double cost = 0.0;
    int quantity = 0;

    if (!(in >> std::quoted(name)
             >> std::quoted(owner)
             >> cost
             >> quantity
             >> std::quoted(drumType))) {
        throw FileException("Не удалось прочитать запись об ударном инструменте");
    }

    return new Drum(drumType, name, cost, quantity, owner);
}
