cmake_minimum_required(VERSION 3.10)
project(tema5)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(tema5 src/main.cpp include/Buffer.cpp include/Shape.cpp)