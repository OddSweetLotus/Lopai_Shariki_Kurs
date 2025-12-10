cmake_minimum_required(VERSION 3.16)

find_package(Qt6 REQUIRED COMPONENTS Core Test Widgets)

add_executable(test_game
    test_game.cpp
    test_game.hpp
)

target_include_directories(test_game PUBLIC ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(test_game PRIVATE
    Qt::Core
    Qt::Test
    Qt::Widgets
    game_logic
)

add_test(NAME GameLogicTests COMMAND test_game)
