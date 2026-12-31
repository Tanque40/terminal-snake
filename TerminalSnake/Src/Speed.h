#pragma once

#include <chrono>

// Time between two steps of the snake. It shrinks with every food eaten.
// `startSpeed` is in tenths of a cell per second.
std::chrono::milliseconds tickInterval(int score, int startSpeed);
