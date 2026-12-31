#include "Renderer.h"

#include <vector>

std::string renderFrame(const Game& game) {
	std::vector<std::string> cells(game.height(), std::string(game.width(), ' '));
	if (const auto food = game.food()) cells[food->y][food->x] = '*';
	for (const Point& segment : game.snake()) cells[segment.y][segment.x] = 'o';
	const Point head = game.snake().front();
	cells[head.y][head.x] = '@';

	std::string wall;
	for (int x = 0; x < game.width() + 1; ++x) wall += "# ";
	wall += "#\n";

	std::string frame = "Score: " + std::to_string(game.score());
	if (game.status() == Status::Lost) frame += " | Game over";
	if (game.status() == Status::Won) frame += " | You win!";
	frame += "\n" + wall;
	for (const std::string& row : cells) {
		frame += "# ";
		for (const char cell : row) {
			frame += cell;
			frame += ' ';
		}
		frame += "#\n";
	}
	return frame + wall + "Arrows: move | R: restart | Q: quit\n";
}
