#include "MiniTest.h"
#include "Speed.h"

using std::chrono::milliseconds;

// --- Cycle 10: speed ---

TEST(starts_slowly) {
	CHECK(tickInterval(0) == milliseconds(200));
}

// --- Cycle 12: constant speed gain ---

TEST(each_food_adds_the_same_speed) {
	CHECK(tickInterval(10) == milliseconds(166)); // 6 cells per second
	CHECK(tickInterval(50) == milliseconds(100)); // 10 cells per second
	for (int score = 0; score < 90; ++score) {
		const double before = 1000.0 / tickInterval(score).count();
		const double after = 1000.0 / tickInterval(score + 1).count();
		// Whole milliseconds make each step slightly uneven.
		CHECK(after - before >= 0 && after - before < 0.3);
	}
}

TEST(speed_stops_increasing_while_still_playable) {
	CHECK(tickInterval(90) == milliseconds(71));
	CHECK(tickInterval(93) == milliseconds(70));
	CHECK(tickInterval(297) == milliseconds(70));
}
