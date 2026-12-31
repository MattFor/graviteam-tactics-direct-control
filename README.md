# Graviteam Tactics Direct Control

[![CI](https://github.com/MattFor/graviteam-tactics-direct-control/actions/workflows/ci.yml/badge.svg)](https://github.com/MattFor/graviteam-tactics-direct-control/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/v/release/MattFor/graviteam-tactics-direct-control)](https://github.com/MattFor/graviteam-tactics-direct-control/releases/latest)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
![|](https://img.shields.io/badge/-6e7681?style=flat)
[![Discord](https://img.shields.io/badge/Discord-5865F2?logo=discord&logoColor=white)](https://discord.gg/T2yNra8A9x)
[![Ko-fi](https://img.shields.io/badge/Ko--fi-FF5E5B?logo=kofi&logoColor=white)](https://ko-fi.com/mattfor)

Mod for Graviteam Tactics and Steel Armor: Blaze of War that gives direct control of any vehicle, gun or soldier.

![Four views of Direct Control: a T-34 with its platoon, the view out of the hatch of a Churchill, a half-track with its squad, and a soldier in first person](docs/images/showcase.png)

## Features

- Select a tank, car, gun, aircraft or soldier and press `\`. Drive with W A S D and aim with the mouse.
- Look through the real sight of the gun or out of the hatch. A circle shows where the shell will hit.
- The status panel shows the kinds of ammunition, the damage, the crew, the loading time and the fuel.
- Take any place of the crew that has a weapon. The others work on.
- Play a soldier from behind or in first person: sprint, lie down, throw grenades, ride.
- All keys can be changed in the game. Press `\` again, and the game's AI has the unit back.

## Requirements

- Tunisia 1943, Mius-Front or Steel Armor from Steam, on Windows 11 or on Linux with Proton.
- [Graviteam Tactics Modkit](https://github.com/MattFor/graviteam-tactics-modkit) 1.5.0 or later, which loads the mod.

## Install

Run this in the game folder (Steam: Manage, Browse local files). The first zip is the modkit:

```sh
curl -LO https://github.com/MattFor/graviteam-tactics-modkit/releases/latest/download/graviteam-tactics-modkit.zip
curl -LO https://github.com/MattFor/graviteam-tactics-direct-control/releases/latest/download/graviteam-tactics-direct-control.zip
unzip graviteam-tactics-modkit.zip
unzip graviteam-tactics-direct-control.zip
```

On Windows, extract both zips into the game folder.

Steel Armor needs the two zips with `-steel-armor` in the name.

On Linux, set the Steam launch options to `WINEDLLOVERRIDES="dinput8,dbghelp,x3daudio1_7=n,b" %command%`
for the first start. The modkit saves this setting. Then clear them.

## Usage

In a battle, select a unit and press `\`:

| Key                | Action                                            |
|--------------------|---------------------------------------------------|
| `\`                | Take the selected unit, or release it             |
| `W` `A` `S` `D`    | Drive and turn; a soldier goes in the view        |
| `Shift`, `C`       | A soldier sprints; he lies down or stands up      |
| Mouse              | Aim                                               |
| Left mouse button  | Fire the weapon in use                            |
| Right mouse button | Fire the other weapon on the mount; aim a rifle   |
| `V`                | Sight view; first person of a soldier             |
| `B`, `Z`           | Commander's view; stronger magnification          |
| `R`                | The next type of shell                            |
| `Q`, `E`           | The next place of the crew; the next weapon of it |
| `G`                | Smoke launcher or bombs; a soldier's grenade      |
| `F`                | A soldier gets into a vehicle or to a gun, or out |
| `F1`, `Insert`     | Show the controls; change them                    |

[The guide](docs/guide.md) has all keys, views, aim marks, options and limits.

## Building

With CMake and MinGW-w64. For Steel Armor: preset `mingw32`, folder `build32`.

```sh
cmake --preset mingw && cmake --build --preset mingw
cmake --install build --prefix "GAME FOLDER"
tests/battle    # needs the gtctl of the modkit on PATH
```

## Removal

Delete `direct-control.dll` and `direct-control.ini` from `modkit/mods` in the game folder.

## License

MIT, see [LICENSE](LICENSE). By [MattFor](https://github.com/MattFor).

This project is not affiliated with [Graviteam](https://graviteam.com/). It holds no game files.
