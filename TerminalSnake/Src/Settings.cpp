#include "Settings.h"

const DifficultyInfo& info(Difficulty difficulty) {
	static constexpr DifficultyInfo easy{"Easy", 40, 0};
	static constexpr DifficultyInfo normal{"Normal", 50, 2};
	static constexpr DifficultyInfo hard{"Hard", 70, 4};
	switch (difficulty) {
		case Difficulty::Easy: return easy;
		case Difficulty::Normal: return normal;
		case Difficulty::Hard: return hard;
	}
	return normal;
}

const BoardInfo& info(BoardSize size) {
	static constexpr BoardInfo small{"Small", 20, 15};
	static constexpr BoardInfo medium{"Medium", 30, 20};
	static constexpr BoardInfo large{"Large", 40, 25};
	switch (size) {
		case BoardSize::Small: return small;
		case BoardSize::Medium: return medium;
		case BoardSize::Large: return large;
	}
	return small;
}

int obstacleCount(const Settings& settings) {
	const BoardInfo& board = info(settings.board);
	return board.width * board.height * info(settings.difficulty).obstaclePercent / 100;
}
