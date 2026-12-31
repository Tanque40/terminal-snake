#include "Speed.h"

#include <algorithm>

namespace {

using std::chrono::milliseconds;

constexpr milliseconds slowest{200};
constexpr milliseconds fastest{70};
constexpr milliseconds gainPerFood{5};

} // namespace

milliseconds tickInterval(int score) {
	return std::max(fastest, slowest - score * gainPerFood);
}
