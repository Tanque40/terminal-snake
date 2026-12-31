#pragma once

#include "Game.h"

#include <random>
#include <vector>

// Picks random cells for obstacles. They never touch each other or the walls,
// not even diagonally, so they cannot create dead ends or closed-off areas.
// The row where the snake starts is left free.
std::vector<Point> placeObstacles(int width, int height, int count, std::mt19937& random);
