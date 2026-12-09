#pragma once

#include "Base.h"

#include <iosfwd>
#include <string>

class StringInstrument final : public Base {
private:
    std::string manufacturer_;
    std::string description_;

public:
    StringInstrument();
    StringInstrument(const std::string& name,
                     const std::string& owner,
                     const std::string& manufacturer,
                     double cost,
                     int quantity,
                     const std::string& description);
    StringInstrument(const StringInstrument& other);
    ~StringInstrument() override;

    StringInstrument& operator=(const StringInstrument& other);

    const std::string& getManufacturer() const;
    const std::string& getDescription() const;
    void setManufacturer(const std::string& manufacturer);
    void setDescription(const std::string& description);

    std::string getKind() const override;
    Base* clone() const override;
    void print(std::ostream& out) const override;
    void edit() override;
    void save(std::ostream& out) const override;

    static StringInstrument* loadFromStream(std::istream& in);
};
