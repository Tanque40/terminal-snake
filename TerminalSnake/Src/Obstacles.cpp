#include "Obstacles.h"

#include <algorithm>
#include <cstdlib>

std::vector<Point> placeObstacles(int width, int height, int count, std::mt19937& random) {
	std::vector<Point> candidates;
	for (int y = 1; y < height - 1; ++y) {
		if (y == height / 2) continue;
		for (int x = 1; x < width - 1; ++x) candidates.push_back({x, y});
	}
	std::ranges::shuffle(candidates, random);

	std::vector<Point> obstacles;
	for (const Point& cell : candidates) {
		if (static_cast<int>(obstacles.size()) >= count) break;
		const bool touchesAnother = std::ranges::any_of(obstacles, [&](const Point& other) {
			return std::abs(cell.x - other.x) <= 1 && std::abs(cell.y - other.y) <= 1;
		});
		if (!touchesAnother) obstacles.push_back(cell);
	}
	return obstacles;
}
