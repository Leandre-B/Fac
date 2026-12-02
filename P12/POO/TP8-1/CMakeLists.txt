cmake_minimum_required(VERSION 3.31.0)
project(TP8-1 LANGUAGES CXX)

find_package(Qt6Widgets REQUIRED)
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

add_executable(TP8-1 main.cc
    calcul.hh calcul.cc)
if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(TP8-1 PRIVATE -Wall -Wpedantic)
endif()
target_link_libraries(TP8-1 Qt6::Widgets)
