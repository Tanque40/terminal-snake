#include "Renderer.h"

#include <array>
#include <cstddef>
#include <vector>

namespace {

// Sides on which a segment touches its neighbors in the body.
enum Side : unsigned { up = 1, down = 2, left = 4, right = 8 };

unsigned sideTowards(Point from, Point to) {
	if (to.y < from.y) return up;
	if (to.y > from.y) return down;
	return to.x < from.x ? left : right;
}

// Indexed by the combination of sides; the single-sided ones are the tail.
constexpr std::array<const char*, 16> bodyGlyphs = {
	" ", "╹", "╻", "┃", "╸", "┛", "┓", "┫", "╺", "┗", "┏", "┣", "━", "┻", "┳", "╋",
};

std::string repeat(const char* text, int times) {
	std::string result;
	for (int i = 0; i < times; ++i) result += text;
	return result;
}

} // namespace

std::string renderFrame(const Game& game) {
	// Each cell is a string because Unicode glyphs take several bytes.
	std::vector<std::vector<std::string>> cells(game.height(), std::vector<std::string>(game.width(), "  "));
	if (const auto food = game.food()) cells[food->y][food->x] = "◆ ";

	const auto& snake = game.snake();
	for (std::size_t i = 0; i < snake.size(); ++i) {
		unsigned sides = 0;
		if (i > 0) sides |= sideTowards(snake[i], snake[i - 1]);
		if (i + 1 < snake.size()) sides |= sideTowards(snake[i], snake[i + 1]);

		std::string glyph = bodyGlyphs[sides];
		if (i == 0) glyph = game.status() == Status::Lost ? "╳" : "●";
		// The second column bridges the gap to the cell on the right.
		cells[snake[i].y][snake[i].x] = glyph + (sides & right ? "━" : " ");
	}

	const std::string horizontalWall = repeat("─", 2 * game.width() + 1);
	std::string frame = "Score: " + std::to_string(game.score());
	if (game.status() == Status::Lost) frame += " │ Game over";
	if (game.status() == Status::Won) frame += " │ You win!";
	frame += "\n╭" + horizontalWall + "╮\n";
	for (const auto& row : cells) {
		frame += "│ ";
		for (const std::string& cell : row) frame += cell;
		frame += "│\n";
	}
	return frame + "╰" + horizontalWall + "╯\n←↑↓→ move │ R restart │ Q quit\n";
}
