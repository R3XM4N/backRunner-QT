cmake_minimum_required(VERSION 3.16)
project(backRunner LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(backRunner main.cpp)
target_link_libraries(backRunner PRIVATE Qt6::Widgets)
