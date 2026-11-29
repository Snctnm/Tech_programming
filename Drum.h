#pragma once

#include "Base.h"

#include <iosfwd>
#include <string>

class Drum final : public Base {
private:
    std::string drumType_;

public:
    Drum();
    Drum(const std::string& drumType,
         const std::string& name,
         double cost,
         int quantity,
         const std::string& owner);
    Drum(const Drum& other);
    ~Drum() override;

    Drum& operator=(const Drum& other);

    const std::string& getDrumType() const;
    void setDrumType(const std::string& drumType);

    std::string getKind() const override;
    Base* clone() const override;
    void print(std::ostream& out) const override;
    void edit() override;
    void save(std::ostream& out) const override;

    static Drum* loadFromStream(std::istream& in);
};
