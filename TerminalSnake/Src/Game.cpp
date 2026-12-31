#include "Game.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace {

// More pending turns would make the snake feel laggy.
constexpr std::size_t maxPendingTurns = 2;

Point step(Point from, Direction direction) {
	switch (direction) {
		case Direction::Up: return {from.x, from.y - 1};
		case Direction::Down: return {from.x, from.y + 1};
		case Direction::Left: return {from.x - 1, from.y};
		case Direction::Right: return {from.x + 1, from.y};
	}
	return from;
}

bool isVertical(Direction direction) {
	return direction == Direction::Up || direction == Direction::Down;
}

} // namespace

Game::Game(int width, int height, FoodPicker pickFood, std::vector<Point> obstacles)
	: width_(width), height_(height), pickFood_(std::move(pickFood)), obstacles_(std::move(obstacles)) {
	if (width < 4 || height < 1) throw std::invalid_argument("The board must be at least 4x1");

	const Point head{width / 2, height / 2};
	snake_ = {head, {head.x - 1, head.y}, {head.x - 2, head.y}};
	placeFood();
}

void Game::turn(Direction direction) {
	if (status_ != Status::Playing) return;

	// Compare with the last pending turn, not the current direction, so that
	// "up, left" within a single tick does not become a U-turn.
	const Direction last = turns_.empty() ? direction_ : turns_.back();
	const bool sameAxis = isVertical(direction) == isVertical(last);
	if (!sameAxis && turns_.size() < maxPendingTurns) turns_.push_back(direction);
}

void Game::tick() {
	if (status_ != Status::Playing) return;

	if (!turns_.empty()) {
		direction_ = turns_.front();
		turns_.pop_front();
	}
	const Point next = step(snake_.front(), direction_);
	const bool eats = next == food_;

	const bool hitsWall = next.x < 0 || next.x >= width_ || next.y < 0 || next.y >= height_;
	// The tail is excluded because it leaves its cell on this same tick.
	const bool hitsBody = std::find(snake_.begin(), snake_.end() - 1, next) != snake_.end() - 1;
	const bool hitsObstacle = std::ranges::find(obstacles_, next) != obstacles_.end();
	if (hitsWall || hitsBody || hitsObstacle) {
		status_ = Status::Lost;
		return;
	}

	snake_.push_front(next);
	if (eats) {
		++score_;
		placeFood();
	} else {
		snake_.pop_back();
	}
}

void Game::placeFood() {
	std::vector<Point> freeCells;
	for (int y = 0; y < height_; ++y) {
		for (int x = 0; x < width_; ++x) {
			const Point cell{x, y};
			const bool taken = std::ranges::find(snake_, cell) != snake_.end() ||
				std::ranges::find(obstacles_, cell) != obstacles_.end();
			if (!taken) freeCells.push_back(cell);
		}
	}
	if (freeCells.empty()) {
		food_.reset();
		status_ = Status::Won;
		return;
	}
	food_ = pickFood_(freeCells);
}

void Game::togglePause() {
	if (status_ == Status::Playing) status_ = Status::Paused;
	else if (status_ == Status::Paused) status_ = Status::Playing;
}
