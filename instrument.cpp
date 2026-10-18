#include "instrument.h"

void Instrument::allocateString(char*& dest, const char* src) {
    if (src) {
        dest = new char[strlen(src) + 1];
        strcpy(dest, src);
    } else {
        dest = nullptr;
    }
}

void Instrument::deallocateString(char*& str) {
    if (str) {
        delete[] str;
        str = nullptr;
    }
}

Instrument::Instrument() : cost(0), quantity(0), name(nullptr), ownerFIO(nullptr) {
    std::cout << "[Вызван конструктор по умолчанию instrument]\n";
}

Instrument::Instrument(const char* n, double c, int q, const char* o) : cost(c), quantity(q) {
    std::cout << "[Вызван параметризованный конструктор instrument]\n";
    allocateString(name, n);
    allocateString(ownerFIO, o);
}

Instrument::Instrument(const Instrument& other) : cost(other.cost), quantity(other.quantity) {
    std::cout << "[Вызван конструктор копирования instrument]\n";
    allocateString(name, other.name);
    allocateString(ownerFIO, other.ownerFIO);
}

Instrument::~Instrument() {
    std::cout << "[Вызван деструктор instrument]\n";
    deallocateString(name);
    deallocateString(ownerFIO);
}

Instrument& Instrument::operator=(const Instrument& other) {
    if (this != &other) {
        deallocateString(name);
        deallocateString(ownerFIO);
        cost = other.cost;
        quantity = other.quantity;
        allocateString(name, other.name);
        allocateString(ownerFIO, other.ownerFIO);
    }
    return *this;
}

const char* Instrument::getName() const { return name; }
void Instrument::setName(const char* n) { deallocateString(name); allocateString(name, n); }
double Instrument::getCost() const { return cost; }
void Instrument::setCost(double c) { cost = c; }
int Instrument::getQuantity() const { return quantity; }
void Instrument::setQuantity(int q) { quantity = q; }
const char* Instrument::getOwnerFIO() const { return ownerFIO; }
void Instrument::setOwnerFIO(const char* o) { deallocateString(ownerFIO); allocateString(ownerFIO, o); }