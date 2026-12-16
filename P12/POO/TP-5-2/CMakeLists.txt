cmake_minimum_required(VERSION 3.16)

project(TP-5-2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(TP-5-2 main.cpp
    proprietaire.h
    proprietaire.cc
    banque.h banque.cc)

include(GNUInstallDirs)
install(TARGETS TP-5-2
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
