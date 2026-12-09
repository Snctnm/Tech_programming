#ifndef LAB_EXCEPTION_H
#define LAB_EXCEPTION_H

#include <stdexcept>
#include <string>

class LabException : public std::runtime_error {
public:
    LabException();
    explicit LabException(const std::string& message);
    LabException(const LabException& other);
    ~LabException() override;
};

#endif
