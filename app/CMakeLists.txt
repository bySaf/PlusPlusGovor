cmake_minimum_required(VERSION 3.29)
project(grammar)

set(CMAKE_CXX_STANDARD 20)

add_executable(grammar main.cpp
        ../include/Lexer.h
        ../src/Lexer.cpp
        ../include/Syntaxer.h
        ../src/Syntaxer.cpp)
