#include "Terminal.h"

#include <cerrno>
#include <poll.h>
#include <stdexcept>
#include <string_view>
#include <sys/ioctl.h>
#include <unistd.h>

namespace {

void writeAll(std::string_view text) {
	while (!text.empty()) {
		const ssize_t written = ::write(STDOUT_FILENO, text.data(), text.size());
		if (written < 0) {
			if (errno == EINTR) continue;
			return;
		}
		text.remove_prefix(static_cast<std::size_t>(written));
	}
}

} // namespace

Terminal::Terminal() {
	if (!isatty(STDOUT_FILENO) || tcgetattr(STDIN_FILENO, &original_) != 0) {
		throw std::runtime_error("The game needs an interactive terminal");
	}

	termios raw = original_;
	// No echo and no waiting for Enter. Ctrl-C still works.
	raw.c_lflag &= ~static_cast<tcflag_t>(ICANON | ECHO);
	raw.c_cc[VMIN] = 0;
	raw.c_cc[VTIME] = 0;
	// Ctrl-Z would suspend the game without restoring the terminal.
	raw.c_cc[VSUSP] = _POSIX_VDISABLE;
	if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) != 0) {
		throw std::runtime_error("Could not configure the terminal");
	}

	// Alternate screen (keeps the scrollback), hidden cursor, then clear.
	writeAll("\x1b[?1049h\x1b[?25l\x1b[2J");
}

Terminal::~Terminal() {
	writeAll("\x1b[?25h\x1b[?1049l");
	tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_);
}

bool Terminal::fits(int columns, int rows) {
	winsize size{};
	if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) != 0 || size.ws_col == 0) return true;
	return size.ws_col >= columns && size.ws_row >= rows;
}

void Terminal::draw(const std::string& frame) {
	// Overwrite from the corner instead of clearing the screen, to avoid flicker.
	std::string output = "\x1b[H";
	for (const char c : frame) {
		if (c == '\n') output += "\x1b[K"; // erase leftovers from a longer previous line
		output += c;
	}
	writeAll(output + "\x1b[J");
}

bool Terminal::read(std::chrono::milliseconds timeout, std::string& bytes) {
	pollfd input{STDIN_FILENO, POLLIN, 0};
	const int ready = ::poll(&input, 1, static_cast<int>(timeout.count()));
	if (ready == 0) return true;
	if (ready < 0) return errno == EINTR;

	char buffer[64];
	const ssize_t count = ::read(STDIN_FILENO, buffer, sizeof buffer);
	if (count < 0) return errno == EINTR || errno == EAGAIN;
	bytes.append(buffer, static_cast<std::size_t>(count));
	return count > 0;
}
