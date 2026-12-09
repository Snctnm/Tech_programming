cmake_minimum_required(VERSION 3.16)
project(OrchestraKeeper LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(orchestra
    main.cpp
    Base.cpp
    Drum.cpp
    StringInstrument.cpp
    Wind.cpp
    Keeper.cpp
    Input.cpp
)

if (MSVC)
    target_compile_options(orchestra PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(orchestra PRIVATE -Wall -Wextra -Wpedantic)
endif()
