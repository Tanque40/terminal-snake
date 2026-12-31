#pragma once

#include <chrono>
#include <string>
#include <termios.h>

// Sets up the terminal for the game and restores it on destruction.
class Terminal {
public:
	Terminal();
	~Terminal();
	Terminal(const Terminal&) = delete;
	Terminal& operator=(const Terminal&) = delete;

	// Checks the size; if it cannot be determined, assumes the game fits.
	static bool fits(int columns, int rows);

	void draw(const std::string& frame);

	// Waits up to `timeout` and appends whatever was typed to `bytes`.
	// Returns false if the input was closed.
	bool read(std::chrono::milliseconds timeout, std::string& bytes);

private:
	termios original_{};
};
