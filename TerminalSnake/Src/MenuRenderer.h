#pragma once

#include "Menu.h"
#include "Records.h"
#include "Style.h"

#include <string>

// Returns the current menu screen as text. `message` is shown on the main one.
std::string renderMenu(const Menu& menu, const Records& records, const std::string& message = "",
	Color color = Color::Off);
