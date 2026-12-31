#include "Records.h"

#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include <system_error>

namespace {

std::size_t index(Difficulty difficulty) { return static_cast<std::size_t>(difficulty); }
std::size_t index(BoardSize size) { return static_cast<std::size_t>(size); }

} // namespace

int Records::best(const Settings& settings) const {
	return best_[index(settings.difficulty)][index(settings.board)];
}

bool Records::add(const Settings& settings, int score) {
	int& best = best_[index(settings.difficulty)][index(settings.board)];
	if (score <= best) return false;
	best = score;
	return true;
}

void Records::read(std::istream& input) {
	std::string line;
	while (std::getline(input, line)) {
		std::istringstream fields(line);
		std::string difficultyName;
		std::string boardName;
		int score = 0;
		if (!(fields >> difficultyName >> boardName >> score)) continue;
		for (const Difficulty difficulty : allDifficulties) {
			for (const BoardSize board : allBoardSizes) {
				if (difficultyName == info(difficulty).name && boardName == info(board).name) {
					add({difficulty, board}, score);
				}
			}
		}
	}
}

void Records::write(std::ostream& output) const {
	for (const Difficulty difficulty : allDifficulties) {
		for (const BoardSize board : allBoardSizes) {
			const int score = best({difficulty, board});
			if (score > 0) output << info(difficulty).name << ' ' << info(board).name << ' ' << score << '\n';
		}
	}
}

std::filesystem::path recordsPath() {
	const auto file = std::filesystem::path("terminal-snake") / "records.txt";
	if (const char* data = std::getenv("XDG_DATA_HOME"); data && *data) return data / file;
	if (const char* home = std::getenv("HOME"); home && *home) {
		return std::filesystem::path(home) / ".local" / "share" / file;
	}
	return {};
}

Records loadRecords(const std::filesystem::path& path) {
	Records records;
	std::ifstream file(path);
	records.read(file);
	return records;
}

bool saveRecords(const Records& records, const std::filesystem::path& path) {
	if (path.empty()) return false;
	std::error_code error;
	std::filesystem::create_directories(path.parent_path(), error);

	// Write a copy and swap it in, so a failure cannot leave a half-written file.
	std::filesystem::path temporary = path;
	temporary += ".tmp";
	std::ofstream file(temporary);
	records.write(file);
	file.close();
	if (!file) return false;
	std::filesystem::rename(temporary, path, error);
	return !error;
}
