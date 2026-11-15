cmake_minimum_required(VERSION 3.20)
project(snake LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


add_executable(snake
    Game.cpp
    Shape.cpp
    Snake.cpp
    Boom.cpp
    Cell.cpp
    Rand.cpp
)

target_include_directories(snake PRIVATE headers)