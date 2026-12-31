#include "Speed.h"

#include <algorithm>

namespace {

using std::chrono::milliseconds;

// Speeds in tenths of a cell per second, to work with whole numbers.
constexpr int startSpeed = 50;
constexpr int gainPerFood = 1;
constexpr milliseconds fastest{70};

} // namespace

milliseconds tickInterval(int score) {
	return std::max(fastest, milliseconds(10'000 / (startSpeed + gainPerFood * score)));
}
