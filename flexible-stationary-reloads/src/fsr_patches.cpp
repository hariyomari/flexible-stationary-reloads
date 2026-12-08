#include "fsr_patches.hpp"

#include "fsr_addresses.hpp"
#include "fsr_globals.hpp"
#include "fsr_schema.hpp"
#include "mod-kit/hmk.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iterator>
#include <vector>

using globals::hfApi;
using globals::hfGame;

namespace
{

enum class When : uint8_t
{
    AnyAllowed,
    AllowAir,
    NothingBlocked,
};

enum class Put : uint8_t
{
    Same,
    Written,
    Failed,
};

struct Patch
{
    const char* name;
    uintptr_t rva;
    uint8_t original[9];
    uint8_t replacement[9];
    size_t size;
    When when;
};

struct StateSlot
{
    uintptr_t rva;
    uint8_t original[12];
    size_t size;
    size_t valueOffset;
};

constexpr Patch kPatches[] = {
    {
        .name = "movement flag check",
        .rva = rva::kMovementFlag,
        .original = {0x0F, 0x85, 0x5B, 0xFD, 0xFF, 0xFF},
        .replacement = {0x66, 0x0F, 0x1F, 0x44, 0x00, 0x00},
        .size = 6,
        .when = When::AllowAir,
    },
    {
        .name = "stationary reload state 69 check",
        .rva = rva::kState69Check,
        .original = {0x44, 0x38, 0x68, 0x01, 0x75, 0x60},
        .replacement = {0x44, 0x38, 0x68, 0x01, 0xEB, 0x60},
        .size = 6,
        .when = When::AnyAllowed,
    },
    {
        .name = "blocking states check",
        .rva = rva::kBlockCheck,
        .original = {0x0F, 0x85, 0x65, 0xFD, 0xFF, 0xFF},
        .replacement = {0x66, 0x0F, 0x1F, 0x44, 0x00, 0x00},
        .size = 6,
        .when = When::NothingBlocked,
    },
    {
        .name = "stationary reload cancel rule",
        .rva = rva::kCancelRule,
        .original = {0x14, 0x00, 0x00, 0x00},
        .replacement = {0x00, 0x00, 0x00, 0x00},
        .size = 4,
        .when = When::AnyAllowed,
    },
};

constexpr StateSlot kSlots[] = {
    {
        .rva = rva::kBlockSlot1,
        .original = {0x48, 0xC7, 0x44, 0x24, 0x68, 0x42, 0x00, 0x00, 0x00},
        .size = 9,
        .valueOffset = 5,
    },
    {
        .rva = rva::kBlockSlot2,
        .original = {0x48, 0xC7, 0x44, 0x24, 0x70, 0x62, 0x00, 0x00, 0x00},
        .size = 9,
        .valueOffset = 5,
    },
    {
        .rva = rva::kBlockSlot3,
        .original = {0x48, 0xC7, 0x44, 0x24, 0x78, 0x65, 0x00, 0x00, 0x00},
        .size = 9,
        .valueOffset = 5,
    },
    {
        .rva = rva::kBlockSlot4,
        .original = {0x48, 0xC7, 0x84, 0x24, 0x80, 0x00, 0x00, 0x00, 0x61, 0x00, 0x00, 0x00},
        .size = 12,
        .valueOffset = 8,
    },
};

bool isWanted(const When when, const bool allowAir, const bool allowDive)
{
    switch (when)
    {
        case When::AnyAllowed:
            return allowAir || allowDive;
        case When::AllowAir:
            return allowAir;
        case When::NothingBlocked:
            return allowAir && allowDive;
    }
    return false;
}

bool holds(const uintptr_t rva, const void* bytes, const size_t size)
{
    uint8_t current[12] = {};
    return hfApi->read(hfGame + rva, current, size) == 0 && std::memcmp(current, bytes, size) == 0;
}

Put put(const uintptr_t rva, const void* bytes, const size_t size)
{
    if (holds(rva, bytes, size))
        return Put::Same;
    return hfApi->write(hfGame + rva, bytes, size) == 0 ? Put::Written : Put::Failed;
}
} // namespace

namespace patches
{
bool verify()
{
    for (const Patch& patch : kPatches)
    {
        if (!holds(patch.rva, patch.original, patch.size))
        {
            hmk::log("%s: the bytes are not the expected ones (another game build?)", patch.name);
            return false;
        }
    }

    for (const StateSlot& slot : kSlots)
    {
        if (!holds(slot.rva, slot.original, slot.size))
        {
            hmk::log("0x%llX: the bytes are not the expected ones (another game build?)",
                     static_cast<unsigned long long>(slot.rva));
            return false;
        }
    }
    return true;
}

Result apply(const settings::Settings& settings)
{
    auto r = Result{.success = false, .count = 0, .expected = 0};

    const bool allowAir = settings.allowAir != 0;
    const bool allowDive = settings.allowDive != 0;

    std::vector<uint32_t> blocked;
    if (!allowAir)
    {
        blocked.push_back(98); // jump pack thrusting
        blocked.push_back(97); // jump pack, in the air
    }
    if (!allowDive)
    {
        blocked.push_back(101); // diving
    }

    // with both on the list isn't checked, and with both off it's the game's own
    const bool ownList = allowAir != allowDive;
    bool listChanged = false;

    for (size_t i = 0; i < std::size(kSlots); ++i)
    {
        const StateSlot& slot = kSlots[i];

        uint32_t state = 0;
        std::memcpy(&state, slot.original + slot.valueOffset, sizeof(state));

        // slot i gets blocked[i]; if the list is shorter than 4, repeat the first state
        if (ownList)
            state = (i < blocked.size()) ? blocked[i] : blocked[0];

        r.expected++;
        const Put result = put(slot.rva + slot.valueOffset, &state, sizeof(state));
        if (result == Put::Failed)
        {
            hmk::log("slot 0x%llX: could not be written",
                     static_cast<unsigned long long>(slot.rva));
            continue;
        }

        r.count++;
        listChanged = listChanged || result == Put::Written;
    }

    for (const Patch& patch : kPatches)
    {
        const bool wanted = isWanted(patch.when, allowAir, allowDive);

        r.expected++;
        const Put result = put(patch.rva, wanted ? patch.replacement : patch.original, patch.size);
        if (result == Put::Failed)
        {
            hmk::log("%s: could not be written", patch.name);
            continue;
        }

        r.count++;
        if (result == Put::Written)
            hmk::log("%s: %s", patch.name, wanted ? "patched" : "restored");
    }

    if (listChanged && !ownList)
        hmk::log("blocked states: the game's own");
    if (listChanged && ownList)
    {
        for (const uint32_t state : blocked)
            hmk::log("blocked state: %u", state);
    }

    r.success = (r.count == r.expected);
    return r;
}
} // namespace patches
