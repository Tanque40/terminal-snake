# Alternative to CMake: only needs make and a C++23 compiler.
CXX ?= c++
CXXFLAGS ?= -O2 -g
FLAGS := -std=c++23 -Wall -Wextra -Wpedantic -Ibuild -ITerminalSnake/Src -MMD -MP

SRC := $(filter-out TerminalSnake/Src/Main.cpp,$(wildcard TerminalSnake/Src/*.cpp))
TESTS := $(wildcard TerminalSnake/Tests/*.cpp)
SRC_OBJ := $(SRC:%.cpp=build/make/%.o)
MAIN_OBJ := build/make/TerminalSnake/Src/Main.o
TEST_OBJ := $(TESTS:%.cpp=build/make/%.o)

.PHONY: all run test clean
all: build/TerminalSnake

run: build/TerminalSnake
	./build/TerminalSnake

test: build/TerminalSnakeTests
	./build/TerminalSnakeTests

build/TerminalSnake: $(SRC_OBJ) $(MAIN_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

build/TerminalSnakeTests: $(SRC_OBJ) $(TEST_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

# The template has no variables to substitute, so copying it is enough.
build/TerminalSnake.h: TerminalSnake/Src/TerminalSnake.h.in
	@mkdir -p $(@D)
	cp $< $@

build/make/%.o: %.cpp | build/TerminalSnake.h
	@mkdir -p $(@D)
	$(CXX) $(FLAGS) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf build/make build/TerminalSnake build/TerminalSnakeTests build/TerminalSnake.h

-include $(SRC_OBJ:.o=.d) $(MAIN_OBJ:.o=.d) $(TEST_OBJ:.o=.d)
