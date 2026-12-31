#pragma once

#include "Game.h"

#include <string>

enum class Color { Off, On };

// Returns the game as text. Each cell takes two columns because terminal
// characters are roughly twice as tall as they are wide.
std::string renderFrame(const Game& game, Color color = Color::Off);
