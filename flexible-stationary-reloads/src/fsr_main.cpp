#include "fsr_diagnostics.hpp"
#include "fsr_globals.hpp"
#include "fsr_menu.hpp"
#include "fsr_patches.hpp"
#include "fsr_schema.hpp"
#include "fsr_settings.hpp"
#include "mod-kit/hmk.hpp"
#include "mod-kit/hmk_settings.hpp"

#include <hellforge_mod.h>

#include <atomic>
#include <cstdint>

using globals::hfApi;
using globals::hfGame;
using globals::hfMod;

namespace
{

enum class Game : uint8_t
{
    Loading,
    Unknown, // another game build, nothing is patched
    Patched,
};

// set at the end of gameLoaded; tick waits for it
std::atomic<Game> gGame{Game::Loading};
bool gTicking = false;

void logSettings(const char* what)
{
    const settings::Settings& s = settings::own;
    hmk::log("%s: allow_air=%s allow_dive=%s verbose_logging=%s",
             what,
             s.allowAir ? "on" : "off",
             s.allowDive ? "on" : "off",
             s.verboseLogging ? "on" : "off");
}

void patch()
{
    const patches::Result result = patches::apply(settings::own);
    if (!result.success)
        hmk::log("not fully patched: %d of %d sites are as the settings want them",
                 result.count,
                 result.expected);
}

void gameLoaded(HfMod* mod, HfEvent event, void* user)
{
    hfGame = hfApi->module_base("game.dll", nullptr);

    if (hfGame == 0)
    {
        hmk::log("game.dll not found");
        gGame = Game::Unknown;
        return;
    }

    if (!patches::verify())
    {
        hmk::log("not patched: no patches applied");
        gGame = Game::Unknown;
        return;
    }

    patch();
    logSettings("settings");

    // tick does this when there is one
    if (!gTicking)
        diagnostics::setVerbose(settings::own.verboseLogging != 0);

    gGame = Game::Patched;
}

void tick()
{
    const Game game = gGame;
    if (game == Game::Loading)
        return;

    settings::Settings asked;
    if (menu::take(asked))
    {
        hmk::settings::clamp(settings::kSchema, &asked);
        settings::own = asked;

        logSettings(settings::write() ? "settings menu: applied and saved"
                                      : "settings menu: applied (not saved)");

        if (game == Game::Patched)
            patch();

        menu::publish();
    }

    if (game == Game::Patched)
        diagnostics::setVerbose(settings::own.verboseLogging != 0);
}
} // namespace

extern "C" HF_MOD_EXPORT int hellforge_mod_unload(const HfApi* api, HfMod* mod, uint32_t reason)
{
    hmk::stop();
    return 0;
}

extern "C" HF_MOD_EXPORT int hellforge_mod_init(const HfApi* api, HfMod* mod)
{
    // the settings menu needs sdk 17
    if (api->version < 17)
        return 1;

    hmk::start(api, mod);
    hfApi = api;
    hfMod = mod;
    gGame = Game::Loading;

    settings::load();
    menu::add();
    menu::publish();

    gTicking = hmk::onTick(tick);
    if (!gTicking)
        hmk::log("no game-thread update: the settings menu does nothing");

    if (api->on(mod, HF_EVENT_GAME_LOADED, gameLoaded, nullptr) != 0)
    {
        hmk::stop();
        return 1;
    }
    return 0;
}
