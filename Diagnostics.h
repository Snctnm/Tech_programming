#pragma once

#include <iostream>

inline void logLifecycle(const char* className, const char* action) {
    std::cout << "[ЖЦ объекта] " << className << ": " << action << '\n';
}
