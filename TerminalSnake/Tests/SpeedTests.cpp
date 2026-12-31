#include "MiniTest.h"
#include "Speed.h"

using std::chrono::milliseconds;

// --- Cycle 10: speed ---

TEST(starts_slowly) {
	CHECK(tickInterval(0) == milliseconds(200));
}

TEST(each_food_makes_the_snake_a_little_faster) {
	CHECK(tickInterval(1) == milliseconds(195));
	CHECK(tickInterval(10) == milliseconds(150));
}

TEST(speed_stops_increasing_while_still_playable) {
	CHECK(tickInterval(26) == milliseconds(70));
	CHECK(tickInterval(27) == milliseconds(70));
	CHECK(tickInterval(297) == milliseconds(70));
}
