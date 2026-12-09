#pragma once

#include <string>

namespace Input {
    std::string readLine(const std::string& prompt);
    std::string readNonEmptyString(const std::string& prompt);
    int readInt(const std::string& prompt, int minValue);
    double readDouble(const std::string& prompt, double minValue);
}
