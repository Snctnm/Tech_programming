#pragma once

#include "Base.h"

#include <iosfwd>
#include <string>

class Wind final : public Base {
private:
    std::string manufacturer_;
    std::string defects_;

public:
    Wind();
    Wind(const std::string& name,
         const std::string& manufacturer,
         double cost,
         const std::string& owner,
         int quantity,
         const std::string& defects);
    Wind(const Wind& other);
    ~Wind() override;

    Wind& operator=(const Wind& other);

    const std::string& getManufacturer() const;
    const std::string& getDefects() const;
    void setManufacturer(const std::string& manufacturer);
    void setDefects(const std::string& defects);

    std::string getKind() const override;
    Base* clone() const override;
    void print(std::ostream& out) const override;
    void edit() override;
    void save(std::ostream& out) const override;

    static Wind* loadFromStream(std::istream& in);
};
