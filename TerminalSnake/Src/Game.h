#pragma once

#include <deque>
#include <functional>
#include <optional>
#include <vector>

struct Point {
	int x;
	int y;
	bool operator==(const Point&) const = default;
};

enum class Direction { Up, Down, Left, Right };
enum class Status { Playing, Paused, Lost, Won };

using FoodPicker = std::function<Point(const std::vector<Point>& freeCells)>;

class Game {
public:
	Game(int width, int height, FoodPicker pickFood, std::vector<Point> obstacles = {});

	// Queues a turn; each tick consumes at most one.
	void turn(Direction direction);
	void tick();
	// Pauses or resumes; does nothing once the game is over.
	void togglePause();

	int width() const { return width_; }
	int height() const { return height_; }
	const std::deque<Point>& snake() const { return snake_; }
	const std::vector<Point>& obstacles() const { return obstacles_; }
	// Empty only when the snake fills every free cell.
	std::optional<Point> food() const { return food_; }
	int score() const { return score_; }
	Status status() const { return status_; }

private:
	void placeFood();

	int width_;
	int height_;
	FoodPicker pickFood_;
	std::vector<Point> obstacles_;
	std::deque<Point> snake_;
	Direction direction_ = Direction::Right;
	std::deque<Direction> turns_;
	std::optional<Point> food_;
	int score_ = 0;
	Status status_ = Status::Playing;
};
