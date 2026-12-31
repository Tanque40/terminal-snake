#pragma once

#include <optional>

enum class Key { Up, Down, Left, Right, Enter, Pause, Restart, Quit };

// Turns the bytes sent by the terminal into keys. An arrow is several
// bytes (ESC [ A) that may arrive in separate reads, hence the state.
class KeyParser {
public:
	std::optional<Key> feed(char byte);

private:
	enum class State { Normal, Escape, Sequence };
	State state_ = State::Normal;
};
