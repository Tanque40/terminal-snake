#include "MiniTest.h"
#include "Obstacles.h"
#include "Settings.h"

#include <cstdlib>

// --- Cycle 14: obstacles ---

TEST(obstacles_are_isolated_and_leave_the_starting_row_free) {
	for (const BoardSize size : allBoardSizes) {
		const auto [name, width, height] = info(size);
		const int count = obstacleCount({Difficulty::Hard, size});
		for (unsigned seed = 0; seed < 50; ++seed) {
			std::mt19937 random{seed};
			const auto obstacles = placeObstacles(width, height, count, random);
			CHECK(static_cast<int>(obstacles.size()) == count);

			bool valid = true;
			for (std::size_t i = 0; i < obstacles.size(); ++i) {
				const Point a = obstacles[i];
				valid &= a.x > 0 && a.x < width - 1 && a.y > 0 && a.y < height - 1;
				valid &= a.y != height / 2;
				for (std::size_t j = 0; j < i; ++j) {
					const Point b = obstacles[j];
					valid &= std::abs(a.x - b.x) > 1 || std::abs(a.y - b.y) > 1;
				}
			}
			CHECK(valid);
		}
	}
}

TEST(obstacles_change_between_games) {
	std::mt19937 random{1};
	CHECK(placeObstacles(20, 15, 6, random) != placeObstacles(20, 15, 6, random));
}

TEST(places_as_many_obstacles_as_fit) {
	std::mt19937 random{1};
	CHECK(placeObstacles(4, 1, 5, random).empty());
	CHECK(placeObstacles(5, 4, 100, random).size() < 100);
}
