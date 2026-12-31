#include "MiniTest.h"
#include "Renderer.h"

#include <initializer_list>
#include <string>

namespace {

FoodPicker always(Point point) {
	return [point](const std::vector<Point>&) { return point; };
}

bool contains(const std::string& text, const char* part) {
	return text.find(part) != std::string::npos;
}

// Plays one tick per direction on a 5x5 board and draws the result.
std::string frameAfter(std::initializer_list<Direction> directions) {
	Game game(5, 5, always({0, 4}));
	for (const Direction direction : directions) {
		game.turn(direction);
		game.tick();
	}
	return renderFrame(game);
}

} // namespace

// --- Cycle 6: rendering ---

TEST(draws_walls_snake_food_and_score) {
	const Game game(4, 3, always({3, 0}));
	CHECK(renderFrame(game) ==
		"Score: 0\n"
		"╭─────────╮\n"
		"│       ◆ │\n"
		"│ ╺━━━●   │\n"
		"│         │\n"
		"╰─────────╯\n"
		"←↑↓→ move │ R restart │ Q quit\n");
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

// --- Cycle 8: Unicode snake ---

TEST(body_bends_when_the_snake_turns) {
	CHECK(contains(frameAfter({Direction::Up}),
		"│     ●     │\n"
		"│   ╺━┛     │\n"));
	CHECK(contains(frameAfter({Direction::Down}),
		"│   ╺━┓     │\n"
		"│     ●     │\n"));
	CHECK(contains(frameAfter({Direction::Up, Direction::Right}),
		"│     ┏━●   │\n"
		"│     ╹     │\n"));
	CHECK(contains(frameAfter({Direction::Down, Direction::Right}),
		"│     ╻     │\n"
		"│     ┗━●   │\n"));
}

TEST(body_is_continuous_when_moving_vertically) {
	CHECK(contains(frameAfter({Direction::Up, Direction::Up}),
		"│     ●     │\n"
		"│     ┃     │\n"
		"│     ╹     │\n"));
}

TEST(body_stays_connected_when_moving_left) {
	CHECK(contains(frameAfter({Direction::Up, Direction::Left, Direction::Left}),
		"│ ●━━━╸     │\n"));
}

TEST(head_changes_after_losing) {
	Game game(4, 3, always({0, 0}));
	game.tick();
	CHECK(contains(renderFrame(game), "╺━━━●"));
	game.tick();
	CHECK(contains(renderFrame(game), "╺━━━╳"));
}
