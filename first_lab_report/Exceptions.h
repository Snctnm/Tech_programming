#pragma once

#include <stdexcept>
#include <string>

class ValidationException : public std::runtime_error {
public:
    explicit ValidationException(const std::string& message)
        : std::runtime_error(message) {}
};

class FileException : public std::runtime_error {
public:
    explicit FileException(const std::string& message)
        : std::runtime_error(message) {}
};

class InputException : public std::runtime_error {
public:
    explicit InputException(const std::string& message)
        : std::runtime_error(message) {}
};
