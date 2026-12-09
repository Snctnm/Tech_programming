#include "ROUTE.h"

#include "LabException.h"

#include <iostream>
#include <sstream>
#include <string>

ROUTE::ROUTE()
    : startPoint_("Не задано"), endPoint_("Не задано"), routeNumber_(0) {
    std::cout << "ROUTE Вызван конструктор без параметров.\n";
}

ROUTE::ROUTE(const std::string& startPoint,
             const std::string& endPoint,
             int routeNumber)
    : startPoint_("Не задано"), endPoint_("Не задано"), routeNumber_(0) {
    setStartPoint(startPoint);
    setEndPoint(endPoint);
    setRouteNumber(routeNumber);
    std::cout << "ROUTE Вызван конструктор с параметрами для маршрута № "
              << routeNumber_ << ".\n";
}

ROUTE::ROUTE(const ROUTE& other)
    : startPoint_(other.startPoint_),
      endPoint_(other.endPoint_),
      routeNumber_(other.routeNumber_) {
    std::cout << "ROUTE Вызван конструктор копирования для маршрута № "
              << routeNumber_ << ".\n";
}

ROUTE::~ROUTE() {
    std::cout << "ROUTE Вызван деструктор объекта маршрута № "
              << routeNumber_ << ".\n";
}

ROUTE& ROUTE::operator=(const ROUTE& other) {
    if (this != &other) {
        startPoint_ = other.startPoint_;
        endPoint_ = other.endPoint_;
        routeNumber_ = other.routeNumber_;
    }
    std::cout << "ROUTE Вызван оператор присваивания для маршрута № "
              << routeNumber_ << ".\n";
    return *this;
}

const std::string& ROUTE::getStartPoint() const noexcept {
    return startPoint_;
}

const std::string& ROUTE::getEndPoint() const noexcept {
    return endPoint_;
}

int ROUTE::getRouteNumber() const noexcept {
    return routeNumber_;
}

void ROUTE::setStartPoint(const std::string& startPoint) {
    if (startPoint.empty()) {
        throw LabException("Название начального пункта не может быть пустым.");
    }
    startPoint_ = startPoint;
}

void ROUTE::setEndPoint(const std::string& endPoint) {
    if (endPoint.empty()) {
        throw LabException("Название конечного пункта не может быть пустым.");
    }
    endPoint_ = endPoint;
}

void ROUTE::setRouteNumber(int routeNumber) {
    if (routeNumber <= 0) {
        throw LabException("Номер маршрута должен быть положительным целым числом.");
    }
    routeNumber_ = routeNumber;
}

bool ROUTE::operator<(const ROUTE& other) const noexcept {
    return routeNumber_ < other.routeNumber_;
}

std::istream& operator>>(std::istream& in, ROUTE& route) {
    std::string startPoint;
    std::string endPoint;
    std::string numberLine;

    std::cout << "Введите название начального пункта: ";
    if (!std::getline(in >> std::ws, startPoint)) {
        return in;
    }

    std::cout << "Введите название конечного пункта: ";
    if (!std::getline(in, endPoint)) {
        return in;
    }

    std::cout << "Введите положительный номер маршрута: ";
    if (!std::getline(in, numberLine)) {
        return in;
    }

    std::istringstream numberStream(numberLine);
    int number = 0;
    char extraCharacter = '\0';
    if (!(numberStream >> number) || (numberStream >> extraCharacter)) {
        throw LabException("Номер маршрута должен быть целым числом без дополнительных символов.");
    }

    route.setStartPoint(startPoint);
    route.setEndPoint(endPoint);
    route.setRouteNumber(number);
    return in;
}

std::ostream& operator<<(std::ostream& out, const ROUTE& route) {
    out << "Маршрут № " << route.routeNumber_
        << ": " << route.startPoint_
        << " -> " << route.endPoint_;
    return out;
}
