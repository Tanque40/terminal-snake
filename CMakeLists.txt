cmake_minimum_required(VERSION 3.20)
project(TerminalSnake VERSION 0.1 LANGUAGES CXX)

# Must come before the targets are created so it applies to them.
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)

configure_file(TerminalSnake/Src/TerminalSnake.h.in TerminalSnake.h)

add_library(SnakeCore STATIC
	TerminalSnake/Src/Game.cpp
	TerminalSnake/Src/KeyParser.cpp
	TerminalSnake/Src/Menu.cpp
	TerminalSnake/Src/MenuRenderer.cpp
	TerminalSnake/Src/Obstacles.cpp
	TerminalSnake/Src/Records.cpp
	TerminalSnake/Src/Renderer.cpp
	TerminalSnake/Src/Settings.cpp
	TerminalSnake/Src/Speed.cpp
	TerminalSnake/Src/Terminal.cpp
)
target_include_directories(SnakeCore PUBLIC TerminalSnake/Src "${PROJECT_BINARY_DIR}")

add_executable(TerminalSnake TerminalSnake/Src/Main.cpp)
target_link_libraries(TerminalSnake PRIVATE SnakeCore)

enable_testing()
add_executable(TerminalSnakeTests
	TerminalSnake/Tests/GameTests.cpp
	TerminalSnake/Tests/KeyParserTests.cpp
	TerminalSnake/Tests/MenuRendererTests.cpp
	TerminalSnake/Tests/MenuTests.cpp
	TerminalSnake/Tests/ObstaclesTests.cpp
	TerminalSnake/Tests/RecordsTests.cpp
	TerminalSnake/Tests/RendererTests.cpp
	TerminalSnake/Tests/SettingsTests.cpp
	TerminalSnake/Tests/SpeedTests.cpp
	TerminalSnake/Tests/TestMain.cpp
)
target_link_libraries(TerminalSnakeTests PRIVATE SnakeCore)
add_test(NAME TerminalSnakeTests COMMAND TerminalSnakeTests)
