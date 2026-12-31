#include "KeyParser.h"

std::optional<Key> KeyParser::feed(char byte) {
	if (byte == '\x1b') {
		state_ = State::Escape;
		return std::nullopt;
	}

	if (state_ == State::Escape && (byte == '[' || byte == 'O')) {
		state_ = State::Sequence;
		return std::nullopt;
	}

	if (state_ == State::Sequence) {
		// Parameters (digits, ';'...) come before the final byte of the sequence.
		const bool isFinal = byte >= '@' && byte <= '~';
		if (!isFinal) return std::nullopt;

		state_ = State::Normal;
		switch (byte) {
			case 'A': return Key::Up;
			case 'B': return Key::Down;
			case 'C': return Key::Right;
			case 'D': return Key::Left;
			default: return std::nullopt;
		}
	}

	state_ = State::Normal;
	switch (byte) {
		case '\r': case '\n': return Key::Enter;
		case 'p': case 'P': return Key::Pause;
		case 'q': case 'Q': return Key::Quit;
		case 'r': case 'R': return Key::Restart;
		default: return std::nullopt;
	}
}
