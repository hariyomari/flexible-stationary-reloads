#include "fsr_menu.hpp"

#include "fsr_schema.hpp"
#include "fsr_settings.hpp"
#include "mod-kit/hmk_coop.hpp"
#include "mod-kit/hmk_page.hpp"

namespace
{
const hmk::page::Spec kPage = {
    .schema = &settings::kSchema,
    .title = "flexible stationary reloads",
    .screenName = "Flexible Stationary Reloads settings",
    .legacyNote =
        "your settings file from before 0.2.0 is still in your hellforge mods folder (flexible-stationary-reloads.ini). "
        "its settings are copied over these each time the game starts, so anything you change here reverts when you "
        "restart. close the game and delete that file to keep your changes.",
};
} // namespace

namespace menu
{
void add()
{
    hmk::page::add(kPage);
}

void publish(const hmk::coop::Lobby& lobby)
{
    hmk::page::publish(&settings::own,
                       &settings::inForce,
                       {
                           .hostOn = lobby.hostOn,
                           .hosting = lobby.hosting,
                           .legacy = settings::oldFile,
                       });
}

bool take(settings::Settings& out)
{
    return hmk::page::take(&out);
}
} // namespace menu
