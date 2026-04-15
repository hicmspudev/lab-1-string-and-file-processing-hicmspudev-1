cmake_minimum_required(VERSION 4.1)
project(log_analyzer_solution)

set(CMAKE_CXX_STANDARD 20)

add_executable(log_analyzer_solution
        main.cpp
        Formatting.cpp
        Formatting.h
        LogProcessing.cpp
        LogProcessing.h
)