#pragma once

#include "fsr_schema.hpp"

namespace settings
{
extern Settings own;
extern Settings inForce; // own, with the host's allow_air and allow_dive while joined
extern bool oldFile;     // mods\flexible-stationary-reloads.ini is still there

// reads %LOCALAPPDATA%\hariyomari\flexible-stationary-reloads.ini
void load();
bool write();
} // namespace settings
