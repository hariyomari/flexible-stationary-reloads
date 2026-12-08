#pragma once

#include "mod-kit/hmk_settings.hpp"

#include <cstddef>
#include <cstdint>
#include <iterator>

namespace settings
{

struct Settings
{
    uint8_t allowAir;       // can we perform a reload while in the air (jump/hover pack or falling)
    uint8_t allowDive;      // can we perform a reload while doing a dive?
    uint8_t verboseLogging; //
};

inline constexpr Settings kDefaults = {
    .allowAir = 1,
    .allowDive = 1,
    .verboseLogging = 0,
};

inline constexpr hmk::settings::Setting kSettings[] = {
    {
        .key = "allow_air",
        .kind = hmk::settings::Kind::Toggle,
        .offset = offsetof(Settings, allowAir),
        .flags = hmk::settings::kHostShared,
        .comment =
            "allow_air: Allows stationary reloads while in the air (jump pack, hover pack and falling)\n"
            "allow_dive: Allows stationary reloads while diving\n"
            "In co-op everyone has the host's two.",
        .group = "stationary reloads",
        .label = "reload in the air",
        .tip =
            "allows stationary reloads while airborne with a jump pack or hover pack. falling is allowed while this or "
            "reload while diving is on.",
    },
    {
        .key = "allow_dive",
        .kind = hmk::settings::Kind::Toggle,
        .offset = offsetof(Settings, allowDive),
        .flags = hmk::settings::kHostShared,
        .label = "reload while diving",
        .tip = "allows stationary reloads while diving.",
    },
    {
        .key = "verbose_logging",
        .kind = hmk::settings::Kind::Toggle,
        .offset = offsetof(Settings, verboseLogging),
        .comment = "Logs every reload step and character state change",
        .group = "troubleshooting",
        .label = "verbose logging",
        .tip =
            "writes every reload step and character state change to the mod's log. only useful for reporting a "
            "problem.",
    },
};

inline constexpr hmk::settings::Schema kSchema = {
    .title = "Flexible Stationary Reloads",
    .file = "flexible-stationary-reloads.ini",
    .settings = kSettings,
    .count = std::size(kSettings),
    .retired = nullptr,
    .retiredCount = 0,
    .defaults = &kDefaults,
    .size = sizeof(Settings),
};
} // namespace settings
