#include "MiniTest.h"
#include "Records.h"

#include <filesystem>
#include <random>
#include <sstream>

namespace {

constexpr Settings easySmall{Difficulty::Easy, BoardSize::Small};
constexpr Settings hardLarge{Difficulty::Hard, BoardSize::Large};

} // namespace

// --- Cycle 15: records ---

TEST(only_a_higher_score_is_a_record) {
	Records records;
	CHECK(!records.add(easySmall, 0));
	CHECK(records.add(easySmall, 5));
	CHECK(!records.add(easySmall, 5));
	CHECK(!records.add(easySmall, 3));
	CHECK(records.best(easySmall) == 5);
}

TEST(each_combination_has_its_own_record) {
	Records records;
	records.add(easySmall, 5);
	CHECK(records.best(hardLarge) == 0);
	CHECK(records.add(hardLarge, 1));
}

TEST(records_survive_writing_and_reading) {
	Records original;
	original.add(easySmall, 5);
	original.add(hardLarge, 12);
	std::stringstream file;
	original.write(file);
	CHECK(file.str() == "Easy Small 5\nHard Large 12\n");

	Records copy;
	copy.read(file);
	CHECK(copy.best(easySmall) == 5);
	CHECK(copy.best(hardLarge) == 12);
}

TEST(invalid_lines_are_ignored) {
	std::istringstream file("garbage\nEasy Huge 9\nEasy Small many\nEasy Small -4\n\nHard Large 12\n");
	Records records;
	records.read(file);
	CHECK(records.best(easySmall) == 0);
	CHECK(records.best(hardLarge) == 12);
}

TEST(records_are_saved_to_disk) {
	const auto folder = std::filesystem::temp_directory_path() /
		("terminal-snake-test-" + std::to_string(std::random_device{}()));
	const auto path = folder / "nested" / "records.txt";
	CHECK(loadRecords(path).best(easySmall) == 0);

	Records records;
	records.add(easySmall, 5);
	CHECK(saveRecords(records, path));
	CHECK(loadRecords(path).best(easySmall) == 5);
	CHECK(!saveRecords(records, {}));
	std::filesystem::remove_all(folder);
}
