# Flexible Stationary Reloads

<small>_Disclaimer: Research help from Claude Code (finding where the game blocks the reload), which also helped write the tests; the mod itself is written by me._</small>

A mod for [HellForge](https://github.com/SkyeShade/HellForge) allowing you to perform stationary reloads in more situations: while airborne with a jump pack or hover pack, while falling (not ragdolled), and while diving. It used to be in the game until Arrowhead removed it as a _"bug fix"_.

**Requires HellForge 0.5.0-beta or later, for game build 25480438.**

## Preview

<p>
  <img src="assets/mg-jump-pack.gif" width="560">
</p>

<p>
  <img src="assets/autocannon-dive.gif" width="560">
</p>

## Installation

1. Download the latest release from the [Releases](https://github.com/hariyomari/flexible-stationary-reloads/releases/latest) page.
2. Open the HellForge launcher, go to the Mods page and press Add mods...
3. Pick the zip. You don't need to unpack it.
4. Make sure the mod is switched on, then start the game.

You can also drop the zip directly into your HellForge `mods` folder. That is the `mods` folder inside the folder HellForge is installed in, `%USERPROFILE%\Documents\HellForge\mods` by default.

## Usage

By default, you can press reload in the air or during a dive, the same as on the ground.

The situations that are allowed can be configured in the settings (see [Settings](#settings)).

## Settings

Press Insert in the game to open the settings. Change what you like and press APPLY.

<img src="assets/settings-menu.png" width="450">

In co-op, the settings marked Shared below (with a crown in the menu) use the host's value for everyone in the lobby.

The settings are saved in `flexible-stationary-reloads.ini` in the `userdata\environment\Local\hariyomari` folder inside the folder HellForge is installed in, `%USERPROFILE%\Documents\HellForge\userdata\environment\Local\hariyomari` by default.

The list on the left of the menu has an entry for each mod that uses it. Its SETTINGS MENU entry has the keys that open the menu and the menu's size. Those two are saved in `shared.ini` in the same folder.

| Setting           | Default | Shared | Description                                                                                                |
| ----------------- | ------- | ------ | ---------------------------------------------------------------------------------------------------------- |
| `allow_air`       | `on`    | yes    | Allows stationary reloads while airborne with a jump pack or hover pack.                                   |
| `allow_dive`      | `on`    | yes    | Allows stationary reloads while diving.                                                                    |
| `verbose_logging` | `off`   | no     | Writes every reload step and character state change to the mod's log. Only useful for reporting a problem. |

Falling (off a ledge, for example) is allowed while either setting is on. With both off, the mod changes nothing, and reloads work as in the game without it.

### Upgrading from 0.1.0

If you made `flexible-stationary-reloads.ini` in your HellForge `mods` folder for 0.1.0, delete it and use the settings menu instead. Start the game once first if you want to keep your old settings.

## Troubleshooting

### My changes in the menu are gone after a restart

You still have `flexible-stationary-reloads.ini` from 0.1.0 in your HellForge `mods` folder, and it replaces your settings each time the game starts. Delete it.

### The settings menu doesn't open

Another program or mod may use the same key. With the game closed, change `menu_key` in `shared.ini` (see [Settings](#settings)), for example to `Ctrl+Shift+M` or `F7`.

### The game is stuck at "build mods"

The first time the game starts with a mod that is built from source, HellForge downloads its compiler. This can take a few minutes, and only happens once.

### Something else is wrong

Open an issue on [GitHub](https://github.com/hariyomari/flexible-stationary-reloads/issues) and say what happened. If you can, turn `verbose_logging` on and make it happen again first. Attach `mod-hariyomari.flexible-stationary-reloads.log` and `modloader.log` from the session it happened in. They are in the `game` folder of the newest folder in `logs\sessions`, inside the folder HellForge is installed in.

## Building

The kit the mod shares with other mods is a git submodule in `flexible-stationary-reloads/src/mod-kit`, so clone with submodules:

```sh
git clone --recurse-submodules https://github.com/hariyomari/flexible-stationary-reloads
```

In a clone you already have, run `git submodule update --init`. Without it the `mod-kit` folder is empty and the mod won't build.

HellForge builds the mod from its source when the game starts, so you don't need to build anything to play. To make the release zip yourself, run `scripts\package.bat` (or `scripts/package.sh`) with your HellForge folder:

```powershell
.\scripts\package.bat $env:USERPROFILE\Documents\HellForge        # default HellForge install location
```

The zip is written to `dist`.

## License

[MIT](LICENSE)
