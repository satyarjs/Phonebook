cmake_minimum_required(VERSION 3.20)

project(PhonebookApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(APPLE)
    message(STATUS "Configuring for macOS")
endif()

add_executable(phonebook
    src/main.cpp
    src/PhonebookBST.cpp
)

target_include_directories(phonebook PRIVATE include)
