cmake_minimum_required(VERSION 3.10)
project(tema6)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

include_directories(include)

add_executable(tema6 src/main.cpp include/Counter.cpp)
target_link_libraries(tema6 Threads::Threads)
