#pragma once

#include "Base.h"

#include <cstddef>
#include <iosfwd>
#include <string>

class Keeper {
private:
    Base** items_;
    std::size_t size_;
    std::size_t capacity_;

    void reserve(std::size_t newCapacity);
    void clear() noexcept;
    void swap(Keeper& other) noexcept;

public:
    Keeper();
    Keeper(const Keeper& other);
    ~Keeper();

    Keeper& operator=(const Keeper& other);

    std::size_t getSize() const;
    bool empty() const;

    void add(const Base& instrument);
    void addOwned(Base* instrument);
    void remove(std::size_t index);

    Base& at(std::size_t index);
    const Base& at(std::size_t index) const;
    Base& operator[](std::size_t index);
    const Base& operator[](std::size_t index) const;

    void print(std::ostream& out) const;
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};

std::ostream& operator<<(std::ostream& out, const Keeper& keeper);
