#include "MenuRenderer.h"

namespace {

std::string padLeft(const std::string& text, std::size_t width) {
	return text.size() < width ? std::string(width - text.size(), ' ') + text : text;
}

std::string padRight(const std::string& text, std::size_t width) {
	return text.size() < width ? text + std::string(width - text.size(), ' ') : text;
}

std::string label(MenuItem item, const Settings& settings) {
	switch (item) {
		case MenuItem::Play: return "Play";
		case MenuItem::Difficulty:
			return "Difficulty  ◄ " + std::string(info(settings.difficulty).name) + " ►";
		case MenuItem::Board: {
			const BoardInfo& board = info(settings.board);
			return "Board       ◄ " + std::string(board.name) + " " + std::to_string(board.width) + "x" +
				std::to_string(board.height) + " ►";
		}
		case MenuItem::Records: return "Records";
		case MenuItem::Credits: return "Credits";
		case MenuItem::Quit: return "Quit";
	}
	return "";
}

std::string mainScreen(const Menu& menu, const std::string& message, Color color) {
	std::string text = "\n  " + paint("╺━━━┓ ┏━━━┓ ┏━━", style::body, color) + paint("●", style::head, color) +
		"  " + paint("◆", style::food, color) + "\n      " + paint("┗━┛   ┗━┛", style::body, color) + "\n\n";
	for (const MenuItem item : allMenuItems) {
		const std::string itemLabel = label(item, menu.settings());
		text += "  ";
		text += item == menu.selected() ? paint("► " + itemLabel, style::head, color) : "  " + itemLabel;
		text += "\n";
	}
	text += "\n";
	if (!message.empty()) text += "  " + paint(message, style::notice, color);
	return text + "\n\n↑↓ select │ ←→ change │ Enter accept\n";
}

std::string recordsScreen(const Records& records, Color color) {
	constexpr std::size_t nameWidth = 8;
	constexpr std::size_t columnWidth = 8;

	std::string text = "\n  " + paint("RECORDS", style::head, color) + "\n\n  " + std::string(nameWidth, ' ');
	for (const BoardSize board : allBoardSizes) text += padLeft(info(board).name, columnWidth);
	text += "\n";
	for (const Difficulty difficulty : allDifficulties) {
		text += "  " + padRight(info(difficulty).name, nameWidth);
		for (const BoardSize board : allBoardSizes) {
			const int best = records.best({difficulty, board});
			text += padLeft(best > 0 ? std::to_string(best) : "-", columnWidth);
		}
		text += "\n";
	}
	return text + "\nEnter back\n";
}

std::string creditsScreen(Color color) {
	return "\n  " + paint("CREDITS", style::head, color) +
		"\n\n"
		"  Created by Bruno Vitte\n"
		"  DragonByte\n"
		"\n"
		"  Free software under the GNU GPL v3\n"
		"  github.com/Tanque40/terminal-snake\n"
		"\nEnter back\n";
}

} // namespace

std::string renderMenu(const Menu& menu, const Records& records, const std::string& message, Color color) {
	switch (menu.screen()) {
		case MenuScreen::Main: return mainScreen(menu, message, color);
		case MenuScreen::Records: return recordsScreen(records, color);
		case MenuScreen::Credits: return creditsScreen(color);
	}
	return "";
}
