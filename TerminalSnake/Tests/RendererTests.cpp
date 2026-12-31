#include "MiniTest.h"
#include "Renderer.h"

#include <string>

namespace {

FoodPicker always(Point point) {
	return [point](const std::vector<Point>&) { return point; };
}

bool contains(const std::string& text, const char* part) {
	return text.find(part) != std::string::npos;
}

} // namespace

// --- Cycle 6: rendering ---

TEST(draws_walls_snake_food_and_score) {
	const Game game(4, 3, always({3, 0}));
	CHECK(renderFrame(game) ==
		"Score: 0\n"
		"# # # # # #\n"
		"#       * #\n"
		"# o o @   #\n"
		"#         #\n"
		"# # # # # #\n"
		"Arrows: move | R: restart | Q: quit\n");
}

TEST(announces_a_loss) {
	Game game(4, 3, always({0, 0}));
	game.tick();
	CHECK(!contains(renderFrame(game), "Game over"));
	game.tick();
	CHECK(contains(renderFrame(game), "Game over"));
}

TEST(announces_a_win) {
	Game game(4, 1, always({3, 0}));
	game.tick();
	CHECK(contains(renderFrame(game), "You win!"));
}
