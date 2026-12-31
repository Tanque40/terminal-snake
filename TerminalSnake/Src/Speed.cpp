#include "Speed.h"

#include <algorithm>

namespace {

using std::chrono::milliseconds;

constexpr int gainPerFood = 1; // tenths of a cell per second
constexpr milliseconds fastest{70};

} // namespace

milliseconds tickInterval(int score, int startSpeed) {
	return std::max(fastest, milliseconds(10'000 / (startSpeed + gainPerFood * score)));
}
