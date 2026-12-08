#pragma once

#include "fsr_schema.hpp"

namespace menu
{
void add();
void publish();

// true when apply was pressed, with the menu's settings in out
bool take(settings::Settings& out);
} // namespace menu
