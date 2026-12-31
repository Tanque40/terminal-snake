#include "Menu.h"

#include <cstddef>

namespace {

// Moves through a list of enum values, going around at both ends.
template <typename T, std::size_t N>
T moved(const std::array<T, N>&, T current, int step) {
	const int count = static_cast<int>(N);
	return static_cast<T>((static_cast<int>(current) + step + count) % count);
}

} // namespace

MenuAction Menu::handle(Key key) {
	if (screen_ != MenuScreen::Main) {
		if (key == Key::Enter || key == Key::Quit) screen_ = MenuScreen::Main;
		return MenuAction::None;
	}

	switch (key) {
		case Key::Up: selected_ = moved(allMenuItems, selected_, -1); break;
		case Key::Down: selected_ = moved(allMenuItems, selected_, 1); break;
		case Key::Left: changeOption(-1); break;
		case Key::Right: changeOption(1); break;
		case Key::Enter: return accept();
		case Key::Quit: return MenuAction::Quit;
		default: break;
	}
	return MenuAction::None;
}

MenuAction Menu::accept() {
	switch (selected_) {
		case MenuItem::Play: return MenuAction::Play;
		case MenuItem::Quit: return MenuAction::Quit;
		case MenuItem::Records: screen_ = MenuScreen::Records; break;
		case MenuItem::Credits: screen_ = MenuScreen::Credits; break;
		case MenuItem::Difficulty:
		case MenuItem::Board: changeOption(1); break;
	}
	return MenuAction::None;
}

void Menu::changeOption(int step) {
	if (selected_ == MenuItem::Difficulty) {
		settings_.difficulty = moved(allDifficulties, settings_.difficulty, step);
	} else if (selected_ == MenuItem::Board) {
		settings_.board = moved(allBoardSizes, settings_.board, step);
	}
}
