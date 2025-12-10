cmake_minimum_required(VERSION 3.16)
project(Shariki VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

add_library(game_logic
    src/game.cpp
    src/game.hpp
    src/ball.cpp
    src/ball.hpp
)
target_link_libraries(game_logic PRIVATE Qt::Core Qt::Widgets)
target_include_directories(game_logic PUBLIC ${CMAKE_SOURCE_DIR}/src)

add_executable(Shariki
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.hpp
)

target_link_libraries(Shariki PRIVATE
    Qt::Core
    Qt::Widgets
    game_logic
)

target_include_directories(Shariki PUBLIC ${CMAKE_SOURCE_DIR}/src)

add_subdirectory(tests)
