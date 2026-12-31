#include "Game.h"
#include "KeyParser.h"
#include "Renderer.h"
#include "Speed.h"
#include "Terminal.h"
#include "TerminalSnake.h"

#include <algorithm>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <random>
#include <string>

namespace {

constexpr int boardWidth = 20;
constexpr int boardHeight = 15;

// Title, score, two walls, help, and the line where the cursor ends up.
constexpr int screenColumns = 2 * boardWidth + 3;
constexpr int screenRows = boardHeight + 6;

const std::string title = "Terminal Snake v" + std::to_string(TerminalSnake_VERSION_MAJOR) + "." +
	std::to_string(TerminalSnake_VERSION_MINOR) + "\n";

// The signal only sets a flag; the loop ends and the destructor restores the terminal.
volatile std::sig_atomic_t stopRequested = 0;
void requestStop(int) { stopRequested = 1; }

// Convention followed by many terminal programs: https://no-color.org
Color preferredColor() {
	const char* noColor = std::getenv("NO_COLOR");
	return noColor && *noColor ? Color::Off : Color::On;
}

Game newGame() {
	return Game(boardWidth, boardHeight, [](const std::vector<Point>& freeCells) {
		static std::mt19937 random{std::random_device{}()};
		std::uniform_int_distribution<std::size_t> index(0, freeCells.size() - 1);
		return freeCells[index(random)];
	});
}

void play() {
	using Clock = std::chrono::steady_clock;

	Terminal terminal;
	KeyParser parser;
	Game game = newGame();
	const Color color = preferredColor();
	Clock::time_point nextTick;
	// Shows the current state and gives it a full interval before the next step.
	const auto show = [&] {
		terminal.draw(title + renderFrame(game, color));
		nextTick = Clock::now() + tickInterval(game.score());
	};

	show();
	while (!stopRequested) {
		const auto remaining = std::chrono::ceil<std::chrono::milliseconds>(nextTick - Clock::now());
		std::string bytes;
		if (!terminal.read(std::max(remaining, std::chrono::milliseconds(0)), bytes)) return;

		for (const char byte : bytes) {
			const auto key = parser.feed(byte);
			if (!key) continue;
			switch (*key) {
				case Key::Up: game.turn(Direction::Up); break;
				case Key::Down: game.turn(Direction::Down); break;
				case Key::Left: game.turn(Direction::Left); break;
				case Key::Right: game.turn(Direction::Right); break;
				case Key::Pause: game.togglePause(); show(); break;
				case Key::Restart: game = newGame(); show(); break;
				case Key::Quit: return;
			}
		}

		if (Clock::now() >= nextTick) {
			game.tick();
			show();
		}
	}
}

} // namespace

int main() {
	std::signal(SIGINT, requestStop);
	std::signal(SIGTERM, requestStop);
	std::signal(SIGHUP, requestStop);

	if (!Terminal::fits(screenColumns, screenRows)) {
		std::cerr << "The terminal is too small: it needs at least " << screenColumns
			<< " columns and " << screenRows << " rows.\n";
		return 1;
	}

	try {
		play();
	} catch (const std::exception& error) {
		std::cerr << error.what() << "\n";
		return 1;
	}
	return 0;
}
