#include "MenuRenderer.h"
#include "MiniTest.h"

namespace {

bool contains(const std::string& text, const char* part) {
	return text.find(part) != std::string::npos;
}

Menu menuAfter(std::initializer_list<Key> keys) {
	Menu menu;
	for (const Key key : keys) menu.handle(key);
	return menu;
}

} // namespace

// --- Cycle 17: menu screens ---

TEST(draws_the_main_menu) {
	CHECK(renderMenu(menuAfter({Key::Down}), {}, "Hello") ==
		"\n"
		"  ╺━━━┓ ┏━━━┓ ┏━━●  ◆\n"
		"      ┗━┛   ┗━┛\n"
		"\n"
		"    Play\n"
		"  ► Difficulty  ◄ Normal ►\n"
		"    Board       ◄ Small 20x15 ►\n"
		"    Records\n"
		"    Credits\n"
		"    Quit\n"
		"\n"
		"  Hello\n"
		"\n"
		"↑↓ select │ ←→ change │ Enter accept\n");
}

TEST(highlights_the_selected_item) {
	CHECK(contains(renderMenu(Menu{}, {}, "", Color::On), "\x1b[92m► Play\x1b[0m\n"));
}

TEST(draws_the_records_table) {
	Records records;
	records.add({Difficulty::Easy, BoardSize::Small}, 7);
	records.add({Difficulty::Hard, BoardSize::Large}, 123);
	const Menu menu = menuAfter({Key::Down, Key::Down, Key::Down, Key::Enter});
	CHECK(renderMenu(menu, records) ==
		"\n"
		"  RECORDS\n"
		"\n"
		"             Small  Medium   Large\n"
		"  Easy           7       -       -\n"
		"  Normal         -       -       -\n"
		"  Hard           -       -     123\n"
		"\n"
		"Enter back\n");
}

TEST(draws_the_credits) {
	const std::string screen = renderMenu(menuAfter({Key::Up, Key::Up, Key::Enter}), {});
	CHECK(contains(screen, "CREDITS"));
	CHECK(contains(screen, "Bruno Vitte"));
	CHECK(contains(screen, "Enter back\n"));
}
