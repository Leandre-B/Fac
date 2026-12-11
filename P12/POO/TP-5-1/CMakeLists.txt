cmake_minimum_required(VERSION 3.16)

project(TP-5-1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(TP-5-1
    main.cc
    echiquier.hh
    piece.cc piece.hh
    position.cc position.hh
)

include(GNUInstallDirs)
install(TARGETS TP-5-1
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
