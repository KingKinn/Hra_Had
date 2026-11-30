cmake_minimum_required(VERSION 3.12)
project(Snake LANGUAGES CXX)

add_executable(
    Snake
    "main.cpp"
    "hra.cpp"
    "hra.h"
    "plocha.h"
    "plocha.cpp"
    "had.h"
    "had.cpp"
    "nastavenia.h"
    "ovladanie.h"
    "ovladanie.cpp"
    "statistiky.h"
    "statistiky.cpp"
    "jablko.h"
    "jablko.cpp"
    "suradnice.h"
)

if (CMAKE_VERSION VERSION_GREATER 3.12)
    set_property(TARGET Snake PROPERTY CXX_STANDARD 20)
    set_property(TARGET Snake PROPERTY CXX_STANDARD_REQUIRED ON)
endif()

# Copy the runtime data file beside the executable.
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/nastavenia.txt"
    "${CMAKE_CURRENT_BINARY_DIR}/nastavenia.txt"
    COPYONLY
)

if(NOT EXISTS "${CMAKE_CURRENT_BINARY_DIR}/zebricek.txt")
    configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/zebricek.txt"
        "${CMAKE_CURRENT_BINARY_DIR}/zebricek.txt"
        COPYONLY
    )
endif()