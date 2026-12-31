#include "Menu.h"
#include "MiniTest.h"

#include <initializer_list>

namespace {

MenuAction press(Menu& menu, std::initializer_list<Key> keys) {
	MenuAction last = MenuAction::None;
	for (const Key key : keys) last = menu.handle(key);
	return last;
}

} // namespace

// --- Cycle 16: menu ---

TEST(up_and_down_move_through_the_menu_and_wrap) {
	Menu menu;
	CHECK(menu.selected() == MenuItem::Play);
	press(menu, {Key::Down});
	CHECK(menu.selected() == MenuItem::Difficulty);
	press(menu, {Key::Up, Key::Up});
	CHECK(menu.selected() == MenuItem::Quit);
	press(menu, {Key::Down});
	CHECK(menu.selected() == MenuItem::Play);
}

TEST(enter_plays_or_quits) {
	Menu menu;
	CHECK(press(menu, {Key::Enter}) == MenuAction::Play);
	CHECK(press(menu, {Key::Up, Key::Enter}) == MenuAction::Quit);
}

TEST(left_and_right_change_the_selected_option_and_wrap) {
	Menu menu;
	press(menu, {Key::Down, Key::Right});
	CHECK(menu.settings() == Settings{Difficulty::Hard, BoardSize::Small});
	press(menu, {Key::Right});
	CHECK(menu.settings() == Settings{Difficulty::Easy, BoardSize::Small});
	press(menu, {Key::Down, Key::Left});
	CHECK(menu.settings() == Settings{Difficulty::Easy, BoardSize::Large});
}

TEST(enter_on_an_option_picks_the_next_value) {
	Menu menu;
	CHECK(press(menu, {Key::Down, Key::Down, Key::Enter}) == MenuAction::None);
	CHECK(menu.settings().board == BoardSize::Medium);
}

TEST(left_and_right_do_nothing_on_other_items) {
	Menu menu;
	CHECK(press(menu, {Key::Right, Key::Left, Key::Left}) == MenuAction::None);
	CHECK(menu.settings() == Settings{});
}

TEST(records_and_credits_open_and_go_back) {
	Menu menu;
	press(menu, {Key::Down, Key::Down, Key::Down, Key::Enter});
	CHECK(menu.screen() == MenuScreen::Records);
	press(menu, {Key::Down});
	CHECK(menu.selected() == MenuItem::Records);
	CHECK(press(menu, {Key::Quit}) == MenuAction::None);
	CHECK(menu.screen() == MenuScreen::Main);
	press(menu, {Key::Down, Key::Enter});
	CHECK(menu.screen() == MenuScreen::Credits);
	press(menu, {Key::Enter});
	CHECK(menu.screen() == MenuScreen::Main);
}

TEST(q_quits_from_the_main_screen) {
	Menu menu;
	CHECK(press(menu, {Key::Quit}) == MenuAction::Quit);
}
