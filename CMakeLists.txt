cmake_minimum_required(VERSION 3.15...4.1)
project(MonteCarloPI VERSION 1.0
                     DESCRIPTION "Monte Carlo method pi value estimation"
                     LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23 CACHE STRING "The C++ standard to use")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(main ./src/main.cpp)
