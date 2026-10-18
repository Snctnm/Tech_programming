#ifndef INSTRUMENT_H
#define INSTRUMENT_H

#include <iostream>
#include <fstream>
#include <cstring>

class Instrument {
protected:
    char* name;
    double cost;
    int quantity;
    char* ownerFIO;

    void allocateString(char*& dest, const char* src);
    void deallocateString(char*& str);

public:
    Instrument();
    Instrument(const char* n, double c, int q, const char* o);
    Instrument(const Instrument& other);
    virtual ~Instrument();

    Instrument& operator=(const Instrument& other);

    virtual void display() const = 0;
    virtual void input() = 0;
    virtual void save(std::ofstream& out) const = 0;
    virtual void load(std::ifstream& in) = 0;
    virtual Instrument* clone() const = 0;
    virtual int getTypeCode() const = 0;

    const char* getName() const;
    void setName(const char* n);
    double getCost() const;
    void setCost(double c);
    int getQuantity() const;
    void setQuantity(int q);
    const char* getOwnerFIO() const;
    void setOwnerFIO(const char* o);
};

#endif