# Graviteam Tactics Direct Control

[![CI](https://github.com/MattFor/graviteam-tactics-direct-control/actions/workflows/ci.yml/badge.svg)](https://github.com/MattFor/graviteam-tactics-direct-control/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/v/release/MattFor/graviteam-tactics-direct-control)](https://github.com/MattFor/graviteam-tactics-direct-control/releases/latest)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

Mod for Graviteam Tactics: Tunisia 1943 and Mius-Front that lets you take over any vehicle, gun or soldier.

![Four views of Direct Control: a Sherman fires, a tank drives in Mius-Front, the sight view shows a line of tanks, and a soldier lies in the grass](docs/images/showcase.png)

## Features

- Select a unit and press `\`. You drive it with W A S D and aim with the mouse. The camera follows it.
- It works with tanks, cars, half-tracks, towed guns, mortars, tripod guns and aircraft.
- Take any place of the crew that has a weapon: the gunner, the hull gunner, the commander's machine gun.
- The crew does the rest: the driver shifts gears, the loader loads, the gunner allows for the drop of the shell.
- A soldier walks, runs, lies down, fires, throws grenades, and gets into vehicles and out of them.
- The battle goes on around you. Press `\` again, and the game's AI has the unit back.
- The keys and the camera are settings in `direct-control.ini`.

## Requirements

- Graviteam Tactics: Tunisia 1943 or Mius-Front from Steam. Tested on Linux with Proton; not tested on Windows yet.
- [Graviteam Tactics Modkit](https://github.com/MattFor/graviteam-tactics-modkit) 1.1.0 or later, which loads the mod.

## Install

Run this in the game folder (Steam: Manage, Browse local files). The first zip is the modkit:

```sh
curl -LO https://github.com/MattFor/graviteam-tactics-modkit/releases/latest/download/graviteam-tactics-modkit.zip
curl -LO https://github.com/MattFor/graviteam-tactics-direct-control/releases/latest/download/graviteam-tactics-direct-control.zip
unzip graviteam-tactics-modkit.zip
unzip graviteam-tactics-direct-control.zip
```

On Windows, extract both zips into the game folder and start the game as usual.

On Linux, set the Steam launch options to `WINEDLLOVERRIDES="dinput8,dbghelp=n,b" %command%` for the first start.
The modkit then saves this setting, and you can clear the launch options.

## Usage

In a battle, select a unit and press `\`:

| Key                | Action                                            |
|--------------------|---------------------------------------------------|
| `\`                | Take the selected unit, or release it             |
| `W` `A` `S` `D`    | Drive and turn; a soldier goes where you look     |
| `Space`            | Brake                                             |
| `Shift`, `C`       | A soldier runs; he lies down or stands up         |
| Mouse              | Aim                                               |
| Left mouse button  | Fire the weapon in use                            |
| Right mouse button | Fire the other weapon on the same mount           |
| `Q`, `E`           | The next place of the crew; the next weapon of it |
| `G`                | Smoke launcher or bombs; a soldier's grenade      |
| `F`                | A soldier gets into a vehicle or to a gun, or out |
| `V`, `R`           | Sight view, zoomed in; the next type of shell     |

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
