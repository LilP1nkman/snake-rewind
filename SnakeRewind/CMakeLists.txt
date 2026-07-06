cmake_minimum_required(VERSION 3.16)

project(SnakeRewind VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin")
set(CMAKE_PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin")
set(CMAKE_COMPILE_PDB_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin")

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_executable(SnakeRewind WIN32
    src/main.cpp
    src/game_model.cpp
    src/game_model.h
    src/game_widget.cpp
    src/game_widget.h
    src/main_window.cpp
    src/main_window.h
    src/resources.qrc
)

target_link_libraries(SnakeRewind PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

if(MSVC)
    target_compile_options(SnakeRewind PRIVATE /W4 /permissive-)
else()
    target_compile_options(SnakeRewind PRIVATE -Wall -Wextra -Wpedantic)
endif()
