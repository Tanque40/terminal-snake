cmake_minimum_required(VERSION 3.10)
project(TerminalSnake VERSION 0.1)
add_executable(TerminalSnake TerminalSnake/Src/Main.cpp)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)

configure_file(TerminalSnake/Src/TerminalSnake.h.in TerminalSnake.h)

target_include_directories(TerminalSnake PUBLIC "${PROJECT_BINARY_DIR}")
