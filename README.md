# Graviteam Tactics Direct Control

[![CI](https://github.com/MattFor/graviteam-tactics-direct-control/actions/workflows/ci.yml/badge.svg)](https://github.com/MattFor/graviteam-tactics-direct-control/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/v/release/MattFor/graviteam-tactics-direct-control)](https://github.com/MattFor/graviteam-tactics-direct-control/releases/latest)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

Mod for Graviteam Tactics: Tunisia 1943 and Mius-Front that lets you fight as one tank or one soldier.

![Four views of Direct Control: a Sherman fires its gun, a tank drives in Mius-Front, the sight view aims along a line of tanks, and one soldier lies in the grass with his rifle](docs/images/showcase.png)

## Features

- Select a tank and press `\`. You drive it with W A S D and aim its gun with the mouse. The camera follows it.
- The crew does the rest: the driver shifts gears, the loader loads, the gunner allows for the drop of the shell.
- A sight view zooms in, an aim mark shows where the gun points, and `R` picks the type of shell.
- A soldier on foot walks, runs, lies down, and aims and fires where you look.
- The battle goes on around you. Press `\` again, and the game's AI has the unit back.
- The keys and the camera are settings in `direct-control.ini`.

## Requirements

- Graviteam Tactics: Tunisia 1943 or Mius-Front from Steam. Tested on Linux with Proton; not tested on Windows yet.
- [Graviteam Tactics Modkit](https://github.com/MattFor/graviteam-tactics-modkit) 1.0.2 or later, which loads the mod.

## Install

Run this in the game folder (Steam: Manage, Browse local files). The first zip is the modkit:

```sh
curl -LO https://github.com/MattFor/graviteam-tactics-modkit/releases/latest/download/graviteam-tactics-modkit.zip
curl -LO https://github.com/MattFor/graviteam-tactics-direct-control/releases/latest/download/graviteam-tactics-direct-control.zip
unzip graviteam-tactics-modkit.zip
unzip graviteam-tactics-direct-control.zip
```

On Windows, extract both zips into the game folder. Then start the game as usual. If `modkit/modkit.log` does not
appear on Linux, set the Steam launch options to `WINEDLLOVERRIDES="dinput8=n,b" %command%`. If Mius-Front stops
at its start on Linux, also without mods, set it to Proton 10.0 (Properties, Compatibility).

## Usage

In a battle, select a tank or a soldier on foot and press `\`:

| Key                | Action                                        |
|--------------------|-----------------------------------------------|
| `\`                | Take the selected unit, or release it         |
| `W` `A` `S` `D`    | Drive and turn; a soldier goes where you look |
| `Space`            | Brake                                         |
| `Shift`, `C`       | A soldier runs; he lies down or stands up     |
| Mouse              | Aim                                           |
| Left mouse button  | Fire the main gun, or the soldier's weapon    |
| Right mouse button | Fire the coaxial machine gun                  |
| `V`, `R`           | Sight view, zoomed in; the next type of shell |

[The guide](docs/guide.md) has the aim marks, the settings, the limits and the console command.

## Building

It needs CMake and MinGW-w64. `src/gtmod.h` is a copy of the modkit's header.

```sh
cmake --preset mingw && cmake --build --preset mingw
cmake --install build --prefix "GAME FOLDER"
tests/battle    # plays the saved battle without a window; needs the modkit's gtctl on PATH
```

## Removal

Delete `direct-control.dll` and `direct-control.ini` from `modkit/mods` in the game folder.

## License

MIT, see [LICENSE](LICENSE). By [MattFor](https://github.com/MattFor).

This project is not affiliated with Graviteam. It holds no game files.
