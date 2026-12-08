#include "fsr_settings.hpp"

#include "fsr_schema.hpp"
#include "mod-kit/hmk_settings.hpp"

#include <type_traits>

namespace settings
{
static_assert(sizeof(Settings) <= hmk::settings::kSettingsMax);
static_assert(std::has_unique_object_representations_v<Settings>, "Settings has padding");

Settings own = kDefaults;
Settings inForce = kDefaults;
bool oldFile = false;

void load()
{
    oldFile = hmk::settings::load(kSchema, &own).legacy;
    inForce = own;
}

bool write()
{
    return hmk::settings::write(kSchema, &own, oldFile);
}
} // namespace settings
