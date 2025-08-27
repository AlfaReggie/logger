cmake_minimum_required(VERSION 3.10)
project(SimpleLogger)

set(CMAKE_CXX_STANDART 14)
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g")

add_executable(logger src/main.cpp)