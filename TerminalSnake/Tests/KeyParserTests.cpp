#include "KeyParser.h"
#include "MiniTest.h"

#include <string_view>
#include <vector>

namespace {

using Keys = std::vector<Key>;

Keys parse(std::string_view bytes) {
	KeyParser parser;
	Keys keys;
	for (const char byte : bytes) {
		if (const auto key = parser.feed(byte)) keys.push_back(*key);
	}
	return keys;
}

} // namespace

// --- Cycle 5: keyboard ---

TEST(recognizes_arrows_in_normal_mode) {
	CHECK(parse("\x1b[A\x1b[B\x1b[C\x1b[D") == Keys{Key::Up, Key::Down, Key::Right, Key::Left});
}

TEST(recognizes_arrows_in_application_mode) {
	CHECK(parse("\x1bOA\x1bOB\x1bOC\x1bOD") == Keys{Key::Up, Key::Down, Key::Right, Key::Left});
}

TEST(recognizes_arrows_with_modifiers) {
	CHECK(parse("\x1b[1;2A") == Keys{Key::Up});
}

TEST(recognizes_quit_and_restart_in_either_case) {
	CHECK(parse("qQrR") == Keys{Key::Quit, Key::Quit, Key::Restart, Key::Restart});
}

TEST(ignores_other_keys_and_sequences) {
	CHECK(parse("ABCD x\x1b[3~\x1b[H").empty());
}

TEST(a_lone_escape_does_not_swallow_the_next_key) {
	CHECK(parse("\x1bq") == Keys{Key::Quit});
	CHECK(parse("\x1b\x1b[A") == Keys{Key::Up});
}

// --- Cycle 11: pause ---

TEST(recognizes_pause_in_either_case) {
	CHECK(parse("pP") == Keys{Key::Pause, Key::Pause});
}

// --- Cycle 16: menu ---

TEST(recognizes_enter) {
	CHECK(parse("\r\n") == Keys{Key::Enter, Key::Enter});
}
