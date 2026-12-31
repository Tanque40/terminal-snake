#pragma once

#include <array>

enum class Difficulty { Easy, Normal, Hard };
enum class BoardSize { Small, Medium, Large };

inline constexpr std::array allDifficulties{Difficulty::Easy, Difficulty::Normal, Difficulty::Hard};
inline constexpr std::array allBoardSizes{BoardSize::Small, BoardSize::Medium, BoardSize::Large};

struct DifficultyInfo {
	const char* name;
	int startSpeed; // tenths of a cell per second
	int obstaclePercent; // share of the board's cells
};

struct BoardInfo {
	const char* name;
	int width;
	int height;
};

const DifficultyInfo& info(Difficulty difficulty);
const BoardInfo& info(BoardSize size);

// What the player chooses in the menu.
struct Settings {
	Difficulty difficulty = Difficulty::Normal;
	BoardSize board = BoardSize::Small;
	bool operator==(const Settings&) const = default;
};

int obstacleCount(const Settings& settings);
