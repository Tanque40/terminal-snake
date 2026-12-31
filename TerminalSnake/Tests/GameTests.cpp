#include "Game.h"
#include "MiniTest.h"

#include <algorithm>
#include <deque>
#include <stdexcept>

namespace {

using Body = std::deque<Point>;

// Places food at the given points, in order; the last one repeats.
FoodPicker foodAt(std::deque<Point> points) {
	return [points](const std::vector<Point>&) mutable {
		const Point next = points.front();
		if (points.size() > 1) points.pop_front();
		return next;
	};
}

// 10x10 board with the food in a corner, out of the way.
Game emptyGame() { return Game(10, 10, foodAt({{0, 0}})); }

} // namespace

// --- Cycle 1: movement ---

TEST(snake_starts_in_the_center_with_three_segments) {
	const Game game = emptyGame();
	CHECK(game.snake() == Body{{5, 5}, {4, 5}, {3, 5}});
	CHECK(game.status() == Status::Playing);
}

TEST(moves_one_cell_right_on_each_tick) {
	Game game = emptyGame();
	game.tick();
	CHECK(game.snake() == Body{{6, 5}, {5, 5}, {4, 5}});
}

// --- Cycle 2: direction ---

TEST(turns_in_all_four_directions) {
	Game game = emptyGame();
	game.turn(Direction::Up);
	game.tick();
	CHECK(game.snake().front() == Point{5, 4});
	game.turn(Direction::Left);
	game.tick();
	CHECK(game.snake().front() == Point{4, 4});
	game.turn(Direction::Down);
	game.tick();
	CHECK(game.snake().front() == Point{4, 5});
	game.turn(Direction::Right);
	game.tick();
	CHECK(game.snake().front() == Point{5, 5});
}

TEST(ignores_180_degree_turns) {
	Game game = emptyGame();
	game.turn(Direction::Left);
	game.tick();
	CHECK(game.snake().front() == Point{6, 5});
}

TEST(two_quick_turns_apply_on_successive_ticks) {
	Game game = emptyGame();
	game.turn(Direction::Up);
	game.turn(Direction::Left);
	game.tick();
	CHECK(game.snake().front() == Point{5, 4});
	game.tick();
	CHECK(game.snake().front() == Point{4, 4});
}

TEST(holding_an_arrow_does_not_block_the_next_turn) {
	Game game = emptyGame();
	for (int i = 0; i < 20; ++i) game.turn(Direction::Up);
	game.turn(Direction::Left);
	game.tick();
	game.tick();
	CHECK(game.snake().front() == Point{4, 4});
}

// --- Cycle 3: food ---

TEST(food_can_only_appear_on_free_cells) {
	std::vector<Point> offered;
	const Game game(10, 10, [&](const std::vector<Point>& freeCells) {
		offered = freeCells;
		return freeCells.front();
	});
	CHECK(offered.size() == 97);
	for (const Point& cell : game.snake()) {
		CHECK(std::ranges::find(offered, cell) == offered.end());
	}
	CHECK(game.food() == Point{0, 0});
}

TEST(eating_grows_scores_and_replaces_the_food) {
	Game game(10, 10, foodAt({{6, 5}, {1, 1}}));
	CHECK(game.score() == 0);
	game.tick();
	CHECK(game.snake() == Body{{6, 5}, {5, 5}, {4, 5}, {3, 5}});
	CHECK(game.score() == 1);
	CHECK(game.food() == Point{1, 1});
	game.tick();
	CHECK(game.snake().size() == 4);
}

// --- Cycle 4: end of the game ---

TEST(hitting_any_wall_ends_the_game) {
	for (const Direction direction : {Direction::Up, Direction::Down, Direction::Left, Direction::Right}) {
		Game game(10, 10, foodAt({{0, 0}}));
		// Going left requires turning up first.
		if (direction == Direction::Left) game.turn(Direction::Up);
		game.turn(direction);
		int ticks = 0;
		while (game.status() == Status::Playing && ticks < 20) {
			game.tick();
			++ticks;
		}
		CHECK(game.status() == Status::Lost);
		const Point head = game.snake().front();
		CHECK(head.x >= 0 && head.x < 10 && head.y >= 0 && head.y < 10);
	}
}

TEST(hitting_the_body_ends_the_game) {
	Game game(10, 10, foodAt({{6, 5}, {7, 5}, {0, 0}}));
	game.tick();
	game.tick();
	for (const Direction direction : {Direction::Down, Direction::Left, Direction::Up}) {
		CHECK(game.status() == Status::Playing);
		game.turn(direction);
		game.tick();
	}
	CHECK(game.status() == Status::Lost);
}

TEST(can_enter_the_cell_the_tail_is_leaving) {
	Game game(10, 10, foodAt({{6, 5}, {0, 0}}));
	game.tick();
	for (const Direction direction : {Direction::Down, Direction::Left, Direction::Up}) {
		game.turn(direction);
		game.tick();
	}
	CHECK(game.status() == Status::Playing);
	CHECK(game.snake().front() == Point{5, 5});
}

TEST(does_not_move_after_losing) {
	Game game = emptyGame();
	for (int i = 0; i < 5; ++i) game.tick();
	CHECK(game.status() == Status::Lost);
	const Body before = game.snake();
	game.turn(Direction::Up);
	game.tick();
	CHECK(game.snake() == before);
}

TEST(filling_the_board_wins_the_game) {
	Game game(4, 1, foodAt({{3, 0}}));
	game.tick();
	CHECK(game.status() == Status::Won);
	CHECK(game.score() == 1);
	CHECK(!game.food());
}

TEST(rejects_a_board_too_small_for_the_snake) {
	bool rejected = false;
	try {
		const Game game(3, 1, foodAt({{0, 0}}));
	} catch (const std::invalid_argument&) {
		rejected = true;
	}
	CHECK(rejected);
}

// --- Cycle 11: pause ---

TEST(does_not_move_while_paused_and_continues_afterwards) {
	Game game = emptyGame();
	const Body before = game.snake();
	game.togglePause();
	CHECK(game.status() == Status::Paused);
	game.tick();
	CHECK(game.snake() == before);
	game.togglePause();
	CHECK(game.status() == Status::Playing);
	game.tick();
	CHECK(game.snake().front() == Point{6, 5});
}

TEST(ignores_arrows_while_paused) {
	Game game = emptyGame();
	game.togglePause();
	game.turn(Direction::Up);
	game.togglePause();
	game.tick();
	CHECK(game.snake().front() == Point{6, 5});
}

TEST(a_finished_game_cannot_be_paused_or_resumed) {
	Game game = emptyGame();
	for (int i = 0; i < 5; ++i) game.tick();
	game.togglePause();
	CHECK(game.status() == Status::Lost);
}

// --- Cycle 14: obstacles ---

TEST(hitting_an_obstacle_ends_the_game) {
	Game game(10, 10, foodAt({{0, 0}}), {{7, 5}});
	game.tick();
	CHECK(game.status() == Status::Playing);
	game.tick();
	CHECK(game.status() == Status::Lost);
}

TEST(food_never_appears_on_an_obstacle) {
	std::vector<Point> offered;
	const Game game(10, 10, [&](const std::vector<Point>& freeCells) {
		offered = freeCells;
		return freeCells.front();
	}, {{0, 0}, {7, 7}});
	CHECK(offered.size() == 95);
	CHECK(game.food() == Point{1, 0});
}

TEST(filling_every_cell_without_an_obstacle_wins) {
	Game game(5, 1, foodAt({{3, 0}}), {{4, 0}});
	game.tick();
	CHECK(game.status() == Status::Won);
}
