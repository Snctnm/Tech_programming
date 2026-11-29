#include "Base.h"

#include "Diagnostics.h"
#include "Exceptions.h"
#include "Input.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

Base::Base()
    : name_("Без названия"),
      owner_("Не указан"),
      cost_(0.0),
      quantity_(0) {
    logLifecycle("Base", "вызван конструктор без параметров");
}

Base::Base(const std::string& name,
           const std::string& owner,
           double cost,
           int quantity)
    : name_("Без названия"),
      owner_("Не указан"),
      cost_(0.0),
      quantity_(0) {
    setName(name);
    setOwner(owner);
    setCost(cost);
    setQuantity(quantity);
    logLifecycle("Base", "вызван конструктор с параметрами");
}

Base::Base(const Base& other)
    : name_(other.name_),
      owner_(other.owner_),
      cost_(other.cost_),
      quantity_(other.quantity_) {
    logLifecycle("Base", "вызван конструктор копирования");
}

Base::~Base() {
    logLifecycle("Base", "вызван деструктор");
}

Base& Base::operator=(const Base& other) {
    if (this != &other) {
        name_ = other.name_;
        owner_ = other.owner_;
        cost_ = other.cost_;
        quantity_ = other.quantity_;
    }
    std::cout << "Выполнено присваивание базовой части объекта.\n";
    return *this;
}

const std::string& Base::getName() const {
    return name_;
}

const std::string& Base::getOwner() const {
    return owner_;
}

double Base::getCost() const {
    return cost_;
}

int Base::getQuantity() const {
    return quantity_;
}

void Base::setName(const std::string& name) {
    if (name.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw ValidationException("Название инструмента не может быть пустым");
    }
    name_ = name;
}

void Base::setOwner(const std::string& owner) {
    if (owner.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw ValidationException("ФИО владельца не может быть пустым");
    }
    owner_ = owner;
}

void Base::setCost(double cost) {
    if (!std::isfinite(cost) || cost < 0.0) {
        throw ValidationException("Стоимость инструмента должна быть неотрицательным числом");
    }
    cost_ = cost;
}

void Base::setQuantity(int quantity) {
    if (quantity < 0) {
        throw ValidationException("Количество инструментов не может быть отрицательным");
    }
    quantity_ = quantity;
}

void Base::edit() {
    std::cout << "Изменение общих характеристик инструмента\n";
    setName(Input::readNonEmptyString("Новое название: "));
    setOwner(Input::readNonEmptyString("Новое ФИО владельца: "));
    setCost(Input::readDouble("Новая стоимость: ", 0.0));
    setQuantity(Input::readInt("Новое количество единиц: ", 0));
}

std::ostream& operator<<(std::ostream& out, const Base& instrument) {
    instrument.print(out);
    return out;
}
