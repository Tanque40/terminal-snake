#pragma once

#include <string>

enum class Color { Off, On };

// Basic ANSI colors, so the game follows the palette of the user's terminal.
namespace style {
inline constexpr const char* wall = "36"; // cyan
inline constexpr const char* body = "32"; // green
inline constexpr const char* head = "92"; // bright green
inline constexpr const char* food = "91"; // bright red
inline constexpr const char* obstacle = "33"; // yellow
inline constexpr const char* notice = "93"; // bright yellow
inline constexpr const char* lost = "91";
inline constexpr const char* won = "92";
} // namespace style

inline std::string paint(const std::string& text, const char* code, Color color) {
	return color == Color::On ? "\x1b[" + std::string(code) + "m" + text + "\x1b[0m" : text;
}
