#pragma once

// Tiny test framework with no external dependencies.
//   TEST(name) { CHECK(condition); }

#include <iostream>
#include <vector>

namespace minitest {

struct Test {
	const char* name;
	void (*run)();
};

inline std::vector<Test>& tests() {
	static std::vector<Test> all;
	return all;
}

inline int& failures() {
	static int count = 0;
	return count;
}

struct Register {
	Register(const char* name, void (*run)()) { tests().push_back({name, run}); }
};

inline void check(bool ok, const char* expression, const char* file, int line) {
	if (ok) return;
	++failures();
	std::cout << "    " << file << ":" << line << ": CHECK(" << expression << ")\n";
}

} // namespace minitest

#define TEST(name) \
	static void name(); \
	static const minitest::Register register_##name{#name, name}; \
	static void name()

#define CHECK(...) minitest::check(static_cast<bool>(__VA_ARGS__), #__VA_ARGS__, __FILE__, __LINE__)
