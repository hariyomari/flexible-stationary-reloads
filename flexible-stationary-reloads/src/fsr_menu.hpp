#pragma once

#include "fsr_schema.hpp"
#include "mod-kit/hmk_coop.hpp"

namespace menu
{
void add();
void publish(const hmk::coop::Lobby& lobby);

// true when apply was pressed, with the menu's settings in out
bool take(settings::Settings& out);
} // namespace menu
