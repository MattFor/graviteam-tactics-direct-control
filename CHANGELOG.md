# Changelog

## [1.1.0] - 07:19 CET 22-12-2026

This version needs the modkit 1.1.0 or later. Update both.

### Added

- Every place of the crew: `Q` goes from the main gun to the hull machine gun or the commander's gun, `E` to the next weapon on the same mount.
- Cars and half-tracks steer with their wheels, towed guns are pushed and turned by their crew, and mortars and tripod guns are carried.
- Aircraft: a plane or a helicopter flies where you look and fires its guns, rockets and missiles. `G` drops its bombs.
- `G` fires the smoke launchers of a tank. A soldier throws a grenade with it.
- `F`: a soldier gets into a vehicle or to a gun, and you go on with it. `F` again gets him out.
- Mortars and howitzers fire in a high arc and choose the charge for the range. A howitzer fires straight at a near point. The text line says when a point is out of range.
- The line of text says how many seconds the weapon still needs to load.
- A unit can be taken from the map. The camera goes down to it.
- A soldier in a vehicle can be selected: you get the vehicle at his place.
- Release files carry a build provenance attestation. Check one with `gh attestation verify FILE -R MattFor/graviteam-tactics-direct-control`.

### Changed

- The camera looks up and down much further, and stays above the ground.

### Fixed

- The menu, the map and the questions of the game work while you have a unit. The mouse was held in the middle of the screen, so the return to the main menu could not be clicked.
- A gunner or commander who stands in the open hatch goes inside, or out to his machine gun. His weapon did not obey before.
- A towed gun stays with you when its squad marches on. Its gunner was never ready to fire before.
- A machine gun in a pillbox aims and fires.
- Time goes back to normal speed when you take a unit. Some missions speed a calm time up, and nobody can drive then.
- The driver and the gunners of a carrier stay with you. They got out with the squad before.
- A very long shell name is cut short. It could crash the game.

## [1.0.0] - 17:34 CET 19-12-2026

### Added

- Drive the selected tank with W A S D, aim with the mouse, fire with the mouse buttons. The camera follows it.
- A sight view, a choice of shell and an aim mark. The gunner allows for the drop of the shell.
- Move a soldier on foot: he walks, runs, lies down, aims and fires.
- Settings for the keys and the camera in `direct-control.ini`.

[1.1.0]: https://github.com/MattFor/graviteam-tactics-direct-control/releases/tag/v1.1.0
[1.0.0]: https://github.com/MattFor/graviteam-tactics-direct-control/releases/tag/v1.0.0
