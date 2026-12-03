
cmake_minimum_required(VERSION 3.16)

project(Bank)

set(CMAKE_CXX_STANDARD 17)

add_executable(Bank main.cpp
        dyrektor.c
        main.c
        klient.c
        pracownik.c)
