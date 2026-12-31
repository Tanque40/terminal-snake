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

std::string renderFrame(const Game& game, Color color, bool newRecord) {
	// Each cell is a string because Unicode glyphs take several bytes.
	std::vector<std::vector<std::string>> cells(game.height(), std::vector<std::string>(game.width(), "  "));
	if (const auto food = game.food()) cells[food->y][food->x] = paint("◆ ", style::food, color);

	for (const Point& cell : game.obstacles()) cells[cell.y][cell.x] = paint("▓▓", style::obstacle, color);

	const auto& snake = game.snake();
	for (std::size_t i = 0; i < snake.size(); ++i) {
		unsigned sides = 0;
		if (i > 0) sides |= sideTowards(snake[i], snake[i - 1]);
		if (i + 1 < snake.size()) sides |= sideTowards(snake[i], snake[i + 1]);

		std::string glyph = bodyGlyphs[sides];
		const char* code = style::body;
		if (i == 0) {
			const bool lost = game.status() == Status::Lost;
			glyph = lost ? "╳" : "●";
			code = lost ? style::lost : style::head;
		}
		// The second column bridges the gap to the cell on the right.
		cells[snake[i].y][snake[i].x] = paint(glyph + (sides & right ? "━" : " "), code, color);
	}

	const std::string horizontalWall = repeat("─", 2 * game.width() + 1);
	std::string frame = "Score: " + std::to_string(game.score());
	if (game.status() == Status::Paused) frame += " │ " + paint("Paused", style::notice, color);
	if (game.status() == Status::Lost) frame += " │ " + paint("Game over", style::lost, color);
	if (game.status() == Status::Won) frame += " │ " + paint("You win!", style::won, color);
	if (newRecord) frame += " │ " + paint("New record!", style::notice, color);
	frame += "\n" + paint("╭" + horizontalWall + "╮", style::wall, color) + "\n";
	for (const auto& row : cells) {
		frame += paint("│", style::wall, color) + " ";
		for (const std::string& cell : row) frame += cell;
		frame += paint("│", style::wall, color) + "\n";
	}
	return frame + paint("╰" + horizontalWall + "╯", style::wall, color) + "\n←↑↓→ move │ P pause │ R restart │ Q menu\n";
}
