#include "Game.h"
#include "KeyParser.h"
#include "Menu.h"
#include "MenuRenderer.h"
#include "Obstacles.h"
#include "Records.h"
#include "Renderer.h"
#include "Speed.h"
#include "Terminal.h"
#include "TerminalSnake.h"

#include <algorithm>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <deque>
#include <exception>
#include <iostream>
#include <optional>
#include <random>
#include <string>

namespace {

using std::chrono::milliseconds;

const std::string title = "Terminal Snake v" + std::to_string(TerminalSnake_VERSION_MAJOR) + "." +
	std::to_string(TerminalSnake_VERSION_MINOR) + "\n";

// The signal only sets a flag; the loops end and the destructor restores the terminal.
volatile std::sig_atomic_t stopRequested = 0;
void requestStop(int) { stopRequested = 1; }

// Two columns per cell plus the walls.
int screenColumns(const BoardInfo& board) { return 2 * board.width + 3; }
// Title, score, two walls, help, and the line where the cursor ends up.
int screenRows(const BoardInfo& board) { return board.height + 6; }

std::string requiredSize(const BoardInfo& board) {
	return std::to_string(screenColumns(board)) + "x" + std::to_string(screenRows(board));
}

bool fits(const BoardInfo& board) { return Terminal::fits(screenColumns(board), screenRows(board)); }

// Convention followed by many terminal programs: https://no-color.org
Color preferredColor() {
	const char* noColor = std::getenv("NO_COLOR");
	return noColor && *noColor ? Color::Off : Color::On;
}

// Hands over keys one at a time and knows when the program has to end.
class Input {
public:
	explicit Input(Terminal& terminal) : terminal_(terminal) {}

	bool open() const { return !closed_ && !stopRequested; }

	// Waits up to `timeout`; returns nothing if no key arrived.
	std::optional<Key> next(milliseconds timeout) {
		if (pending_.empty()) {
			std::string bytes;
			closed_ = !terminal_.read(std::max(timeout, milliseconds(0)), bytes);
			for (const char byte : bytes) {
				if (const auto key = parser_.feed(byte)) pending_.push_back(*key);
			}
		}
		if (pending_.empty()) return std::nullopt;
		const Key key = pending_.front();
		pending_.pop_front();
		return key;
	}

private:
	Terminal& terminal_;
	KeyParser parser_;
	std::deque<Key> pending_;
	bool closed_ = false;
};

class App {
public:
	void run() {
		std::string message;
		show(message);
		while (input_.open()) {
			const auto key = input_.next(milliseconds(500));
			if (!key) continue;
			message.clear();
			switch (menu_.handle(*key)) {
				case MenuAction::Play: message = play(menu_.settings()); break;
				case MenuAction::Quit: return;
				case MenuAction::None: break;
			}
			show(message);
		}
	}

private:
	void show(const std::string& message) {
		terminal_.draw(title + renderMenu(menu_, records_, message, color_));
	}

	Game newGame(const Settings& settings) {
		const BoardInfo& board = info(settings.board);
		const auto pickFood = [this](const std::vector<Point>& freeCells) {
			std::uniform_int_distribution<std::size_t> index(0, freeCells.size() - 1);
			return freeCells[index(random_)];
		};
		return Game(board.width, board.height, pickFood,
			placeObstacles(board.width, board.height, obstacleCount(settings), random_));
	}

	// Plays until the player leaves. Returns a message for the menu, if any.
	std::string play(const Settings& settings) {
		using Clock = std::chrono::steady_clock;

		const BoardInfo& board = info(settings.board);
		if (!fits(board)) return "Needs a terminal of at least " + requiredSize(board);

		Game game = newGame(settings);
		bool newRecord = false;
		bool saved = true;
		const auto keepScore = [&] {
			if (!records_.add(settings, game.score())) return;
			newRecord = true;
			saved = saveRecords(records_, recordsPath_);
		};

		Clock::time_point nextTick;
		// Shows the current state and gives it a full interval before the next step.
		const auto showGame = [&] {
			terminal_.draw(title + renderFrame(game, color_, newRecord));
			nextTick = Clock::now() + tickInterval(game.score(), info(settings.difficulty).startSpeed);
		};

		showGame();
		bool playing = true;
		while (playing && input_.open()) {
			const auto key = input_.next(std::chrono::ceil<milliseconds>(nextTick - Clock::now()));
			if (key) {
				switch (*key) {
					case Key::Up: game.turn(Direction::Up); break;
					case Key::Down: game.turn(Direction::Down); break;
					case Key::Left: game.turn(Direction::Left); break;
					case Key::Right: game.turn(Direction::Right); break;
					case Key::Pause: game.togglePause(); showGame(); break;
					case Key::Restart:
						keepScore();
						game = newGame(settings);
						newRecord = false;
						showGame();
						break;
					case Key::Quit: playing = false; break;
					case Key::Enter: break;
				}
			}
			if (playing && Clock::now() >= nextTick) {
				game.tick();
				if (game.status() == Status::Lost || game.status() == Status::Won) keepScore();
				showGame();
			}
		}
		// Leaving halfway through also counts.
		keepScore();
		return saved ? "" : "The record could not be saved";
	}

	Terminal terminal_;
	Input input_{terminal_};
	Menu menu_;
	std::filesystem::path recordsPath_ = recordsPath();
	Records records_ = loadRecords(recordsPath_);
	std::mt19937 random_{std::random_device{}()};
	Color color_ = preferredColor();
};

} // namespace

int main() {
	std::signal(SIGINT, requestStop);
	std::signal(SIGTERM, requestStop);
	std::signal(SIGHUP, requestStop);

	const BoardInfo& smallest = info(BoardSize::Small);
	if (!fits(smallest)) {
		std::cerr << "The terminal is too small: it must be at least " << requiredSize(smallest) << ".\n";
		return 1;
	}

	try {
		App().run();
	} catch (const std::exception& error) {
		std::cerr << error.what() << "\n";
		return 1;
	}
	return 0;
}
