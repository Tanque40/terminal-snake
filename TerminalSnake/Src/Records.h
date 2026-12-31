#pragma once

#include "Settings.h"

#include <array>
#include <filesystem>
#include <iosfwd>

// Best score for each combination of difficulty and board size.
class Records {
public:
	int best(const Settings& settings) const;

	// Returns true if the score is a new record.
	bool add(const Settings& settings, int score);

	// One record per line: "Easy Small 12". Invalid lines are ignored.
	void read(std::istream& input);
	void write(std::ostream& output) const;

private:
	std::array<std::array<int, allBoardSizes.size()>, allDifficulties.size()> best_{};
};

// Where records are kept for this user; empty if it cannot be determined.
std::filesystem::path recordsPath();

// A missing file is the same as having no records.
Records loadRecords(const std::filesystem::path& path);
bool saveRecords(const Records& records, const std::filesystem::path& path);
