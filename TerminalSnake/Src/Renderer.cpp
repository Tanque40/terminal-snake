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

// Basic ANSI colors, so the game follows the palette of the user's terminal.
constexpr const char* wallStyle = "36"; // cyan
constexpr const char* bodyStyle = "32"; // green
constexpr const char* headStyle = "92"; // bright green
constexpr const char* foodStyle = "91"; // bright red
constexpr const char* pausedStyle = "93"; // bright yellow
constexpr const char* lostStyle = "91";
constexpr const char* wonStyle = "92";

std::string repeat(const char* text, int times) {
	std::string result;
	for (int i = 0; i < times; ++i) result += text;
	return result;
}

} // namespace

std::string renderFrame(const Game& game, Color color) {
	const auto paint = [color](const std::string& text, const char* style) {
		return color == Color::On ? "\x1b[" + std::string(style) + "m" + text + "\x1b[0m" : text;
	};

	// Each cell is a string because Unicode glyphs take several bytes.
	std::vector<std::vector<std::string>> cells(game.height(), std::vector<std::string>(game.width(), "  "));
	if (const auto food = game.food()) cells[food->y][food->x] = paint("◆ ", foodStyle);

	const auto& snake = game.snake();
	for (std::size_t i = 0; i < snake.size(); ++i) {
		unsigned sides = 0;
		if (i > 0) sides |= sideTowards(snake[i], snake[i - 1]);
		if (i + 1 < snake.size()) sides |= sideTowards(snake[i], snake[i + 1]);

		std::string glyph = bodyGlyphs[sides];
		const char* style = bodyStyle;
		if (i == 0) {
			const bool lost = game.status() == Status::Lost;
			glyph = lost ? "╳" : "●";
			style = lost ? lostStyle : headStyle;
		}
		// The second column bridges the gap to the cell on the right.
		cells[snake[i].y][snake[i].x] = paint(glyph + (sides & right ? "━" : " "), style);
	}

	const std::string horizontalWall = repeat("─", 2 * game.width() + 1);
	std::string frame = "Score: " + std::to_string(game.score());
	if (game.status() == Status::Paused) frame += " │ " + paint("Paused", pausedStyle);
	if (game.status() == Status::Lost) frame += " │ " + paint("Game over", lostStyle);
	if (game.status() == Status::Won) frame += " │ " + paint("You win!", wonStyle);
	frame += "\n" + paint("╭" + horizontalWall + "╮", wallStyle) + "\n";
	for (const auto& row : cells) {
		frame += paint("│", wallStyle) + " ";
		for (const std::string& cell : row) frame += cell;
		frame += paint("│", wallStyle) + "\n";
	}
	return frame + paint("╰" + horizontalWall + "╯", wallStyle) + "\n←↑↓→ move │ P pause │ R restart │ Q quit\n";
}
