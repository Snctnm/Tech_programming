#include "RouteList.h"

#include "LabException.h"

#include <iostream>

RouteList::RouteList()
    : RouteList(2) {
    std::cout << "RouteList Вызван конструктор без параметров.\n";
}

RouteList::RouteList(int initialCapacity)
    : routes_(nullptr), size_(0), capacity_(initialCapacity) {
    if (initialCapacity <= 0) {
        throw LabException("Начальная ёмкость списка должна быть положительным числом.");
    }

    routes_ = new ROUTE*[capacity_];
    for (int i = 0; i < capacity_; ++i) {
        routes_[i] = nullptr;
    }

    std::cout << "RouteList Вызван конструктор с параметром. Начальная ёмкость: "
              << capacity_ << ".\n";
}

RouteList::RouteList(const RouteList& other)
    : routes_(nullptr), size_(0), capacity_(other.capacity_) {
    routes_ = new ROUTE*[capacity_];
    for (int i = 0; i < capacity_; ++i) {
        routes_[i] = nullptr;
    }

    try {
        for (int i = 0; i < other.size_; ++i) {
            routes_[i] = new ROUTE(*other.routes_[i]);
            ++size_;
        }
    } catch (...) {
        for (int i = 0; i < size_; ++i) {
            delete routes_[i];
        }
        delete[] routes_;
        throw;
    }

    std::cout << "RouteList Вызван конструктор копирования.\n";
}

RouteList::~RouteList() {
    for (int i = 0; i < size_; ++i) {
        delete routes_[i];
    }
    delete[] routes_;
    std::cout << "RouteList Вызван деструктор.\n";
}

RouteList& RouteList::operator=(const RouteList& other) {
    if (this == &other) {
        std::cout << "RouteList Самоприсваивание: копирование не требуется.\n";
        return *this;
    }

    ROUTE** newRoutes = new ROUTE*[other.capacity_];
    for (int i = 0; i < other.capacity_; ++i) {
        newRoutes[i] = nullptr;
    }

    int copiedCount = 0;
    try {
        for (int i = 0; i < other.size_; ++i) {
            newRoutes[i] = new ROUTE(*other.routes_[i]);
            ++copiedCount;
        }
    } catch (...) {
        for (int i = 0; i < copiedCount; ++i) {
            delete newRoutes[i];
        }
        delete[] newRoutes;
        throw;
    }

    for (int i = 0; i < size_; ++i) {
        delete routes_[i];
    }
    delete[] routes_;

    routes_ = newRoutes;
    size_ = other.size_;
    capacity_ = other.capacity_;

    std::cout << "RouteList Вызван оператор присваивания.\n";
    return *this;
}

int RouteList::getSize() const noexcept {
    return size_;
}

int RouteList::getCapacity() const noexcept {
    return capacity_;
}

ROUTE& RouteList::operator[](int index) {
    if (index < 0 || index >= size_) {
        throw LabException("Индекс маршрута выходит за границы списка.");
    }
    return *routes_[index];
}

const ROUTE& RouteList::operator[](int index) const {
    if (index < 0 || index >= size_) {
        throw LabException("Индекс маршрута выходит за границы списка.");
    }
    return *routes_[index];
}

void RouteList::ensureCapacity() {
    if (size_ < capacity_) {
        return;
    }

    if (capacity_ > 1000000) {
        throw LabException("Достигнут допустимый предел количества маршрутов.");
    }

    const int newCapacity = capacity_ * 2;
    ROUTE** newRoutes = new ROUTE*[newCapacity];
    for (int i = 0; i < newCapacity; ++i) {
        newRoutes[i] = nullptr;
    }

    for (int i = 0; i < size_; ++i) {
        newRoutes[i] = routes_[i];
    }

    delete[] routes_;
    routes_ = newRoutes;
    capacity_ = newCapacity;

    std::cout << "RouteList Динамический массив увеличен до " << capacity_ << " элементов\n";
}

void RouteList::checkPosition(int position, bool allowEndPosition) const {
    const int maxPosition = allowEndPosition ? size_ + 1 : size_;
    if (position < 1 || position > maxPosition) {
        throw LabException("Указана недопустимая позиция. Проверьте номер элемента");
    }
}

void RouteList::addAt(const ROUTE& route, int position) {
    checkPosition(position, true);
    ensureCapacity();

    ROUTE* newRoute = new ROUTE(route);
    const int index = position - 1;

    for (int i = size_; i > index; --i) {
        routes_[i] = routes_[i - 1];
    }

    routes_[index] = newRoute;
    ++size_;
    sortByNumber();

    std::cout << "RouteList Маршрут добавлен. Список отсортирован по номеру\n";
}

void RouteList::removeAt(int position) {
    checkPosition(position, false);
    const int index = position - 1;

    delete routes_[index];
    for (int i = index; i < size_ - 1; ++i) {
        routes_[i] = routes_[i + 1];
    }

    --size_;
    routes_[size_] = nullptr;
    std::cout << "RouteList Маршрут удалён\n";
}

void RouteList::sortByNumber() {
    for (int i = 0; i < size_ - 1; ++i) {
        for (int j = 0; j < size_ - i - 1; ++j) {
            if (*routes_[j + 1] < *routes_[j]) {
                ROUTE* temporary = routes_[j];
                routes_[j] = routes_[j + 1];
                routes_[j + 1] = temporary;
            }
        }
    }
}
