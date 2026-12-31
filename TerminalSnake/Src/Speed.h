#pragma once

#include <chrono>

// Time between two steps of the snake. It shrinks with every food eaten.
std::chrono::milliseconds tickInterval(int score);
