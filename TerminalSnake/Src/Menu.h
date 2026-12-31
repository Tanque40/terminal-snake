#pragma once

#include "KeyParser.h"
#include "Settings.h"

#include <array>

enum class MenuItem { Play, Difficulty, Board, Records, Credits, Quit };
enum class MenuScreen { Main, Records, Credits };
enum class MenuAction { None, Play, Quit };

inline constexpr std::array allMenuItems{
	MenuItem::Play, MenuItem::Difficulty, MenuItem::Board,
	MenuItem::Records, MenuItem::Credits, MenuItem::Quit,
};

// State of the menu. It knows nothing about how it is drawn.
class Menu {
public:
	MenuAction handle(Key key);

	MenuItem selected() const { return selected_; }
	MenuScreen screen() const { return screen_; }
	const Settings& settings() const { return settings_; }

private:
	MenuAction accept();
	void changeOption(int step);

	MenuItem selected_ = MenuItem::Play;
	MenuScreen screen_ = MenuScreen::Main;
	Settings settings_;
};
