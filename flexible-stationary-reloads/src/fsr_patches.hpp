#pragma once

#include "fsr_schema.hpp"

#include <cstdint>

namespace patches
{
struct Result
{
    bool success;
    uint8_t count;
    uint8_t expected;
};

// true when every site holds the game's bytes
bool verify();

// patches or restores every site to match the settings
Result apply(const settings::Settings& settings);
} // namespace patches
