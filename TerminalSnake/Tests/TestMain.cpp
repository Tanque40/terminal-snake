#include "MiniTest.h"

int main() {
	int failedTests = 0;
	for (const auto& test : minitest::tests()) {
		const int before = minitest::failures();
		test.run();
		const bool ok = minitest::failures() == before;
		failedTests += !ok;
		std::cout << (ok ? "[ OK ] " : "[FAIL] ") << test.name << "\n";
	}
	const auto total = minitest::tests().size();
	std::cout << total - failedTests << "/" << total << " tests passed\n";
	return failedTests == 0 && total > 0 ? 0 : 1;
}
