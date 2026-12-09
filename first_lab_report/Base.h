#pragma once

#include <iosfwd>
#include <string>

class Base {
private:
    std::string name_;
    std::string owner_;
    double cost_;
    int quantity_;

public:
    Base();
    Base(const std::string& name,
         const std::string& owner,
         double cost,
         int quantity);
    Base(const Base& other);
    virtual ~Base();

    Base& operator=(const Base& other);

    const std::string& getName() const;
    const std::string& getOwner() const;
    double getCost() const;
    int getQuantity() const;

    void setName(const std::string& name);
    void setOwner(const std::string& owner);
    void setCost(double cost);
    void setQuantity(int quantity);

    virtual std::string getKind() const = 0;
    virtual Base* clone() const = 0;
    virtual void print(std::ostream& out) const = 0;
    virtual void edit();
    virtual void save(std::ostream& out) const = 0;
};

std::ostream& operator<<(std::ostream& out, const Base& instrument);
