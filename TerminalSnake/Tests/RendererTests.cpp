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
		"←↑↓→ move │ P pause │ R restart │ Q menu\n");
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

// --- Cycle 9: color ---

TEST(each_element_has_its_own_color) {
	const std::string frame = renderFrame(Game(4, 3, always({3, 0})), Color::On);
	CHECK(contains(frame, "\x1b[36m╭─────────╮\x1b[0m"));
	CHECK(contains(frame, "\x1b[91m◆ \x1b[0m"));
	CHECK(contains(frame, "\x1b[32m╺━\x1b[0m"));
	CHECK(contains(frame, "\x1b[92m● \x1b[0m"));
}

TEST(result_is_highlighted) {
	Game lost(4, 3, always({0, 0}));
	lost.tick();
	lost.tick();
	CHECK(contains(renderFrame(lost, Color::On), "\x1b[91mGame over\x1b[0m"));
	CHECK(contains(renderFrame(lost, Color::On), "\x1b[91m╳ \x1b[0m"));

	Game won(4, 1, always({3, 0}));
	won.tick();
	CHECK(contains(renderFrame(won, Color::On), "\x1b[92mYou win!\x1b[0m"));
}

TEST(color_does_not_change_the_layout) {
	const Game game(4, 3, always({3, 0}));
	const std::string colored = renderFrame(game, Color::On);
	std::string plain;
	for (std::size_t i = 0; i < colored.size(); ++i) {
		if (colored[i] == '\x1b') i = colored.find('m', i);
		else plain += colored[i];
	}
	CHECK(plain == renderFrame(game));
	CHECK(plain != colored);
}

// --- Cycle 11: pause ---

TEST(announces_the_pause) {
	Game game(4, 3, always({3, 0}));
	CHECK(!contains(renderFrame(game), "Paused"));
	game.togglePause();
	CHECK(contains(renderFrame(game), "Score: 0 │ Paused\n"));
	CHECK(contains(renderFrame(game, Color::On), "\x1b[93mPaused\x1b[0m"));
}

// --- Cycle 17: obstacles and records ---

TEST(draws_obstacles) {
	const Game game(4, 3, always({3, 0}), {{1, 0}});
	CHECK(contains(renderFrame(game), "│   ▓▓  ◆ │\n"));
	CHECK(contains(renderFrame(game, Color::On), "\x1b[33m▓▓\x1b[0m"));
}

TEST(announces_a_new_record) {
	Game game(4, 1, always({3, 0}));
	game.tick();
	CHECK(contains(renderFrame(game, Color::Off, true), "You win! │ New record!\n"));
	CHECK(!contains(renderFrame(game), "New record!"));
}
