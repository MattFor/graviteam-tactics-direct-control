# Changelog

## [1.4.0] - 22:38 CET 29-12-2026

This version needs the modkit 1.5.0 or later.

### Changed

- In the sight view, a movement of the mouse back to the gun stops the turn at once. Before, the view waited until the mouse
  had made up for all that the gun had not turned yet.

### Fixed

- The aim is smooth: all movements of the mouse count, and the sight view follows the gun without steps.
- The cursor is hidden while the player controls a unit. The menu and the map show it again.

## [1.3.0] - 02:09 CET 27-12-2026

### Added

- Steel Armor: Blaze of War, with the zip that has `-steel-armor` in its name. It needs the modkit 1.4.0 or later.

## [1.2.1] - 15:26 CET 26-12-2026

### Fixed

- The key that takes a unit does nothing else in the game. It also switched the arrow for indirect fire on.

## [1.2.0] - 12:49 CET 26-12-2026

This version needs the modkit 1.2.0 or later. Update both.

### Added

- Status panel in the bottom left corner: the ammunition with its kinds (AP, APCBC, HE, Smoke), the loading time, the damage of each part, the crew, the speed and the fuel.
- Commander's view with `B`: look around from his hatch while the gun stays where it is, and give the gunner a target.
- First person for soldiers with `V`. The right mouse button aims.
- A circle shows where the shell will hit, and how far shells spread there.
- Range marks in the sight view, for a player who wants to set the range himself.
- `Z` for a stronger magnification.
- `F1` shows the controls. All keys and values can be changed in the options menu of the mods (`Insert`).

### Changed

- The sight view looks along the real sight of the weapon and turns with the gun. The barrel does not cover it.
- `direct-control.ini` is no longer in the package. The options menu writes it, and a file from an older version stays valid.

### Fixed

- The sight view showed a point up to 3 m beside the gun, so shells did not land where it pointed.
- `Shift` always makes a soldier sprint. He often only jogged.
- A short click fires. A click shorter than a frame was lost.
- The aim point no longer catches a unit that is beside the line of sight.

## [1.1.0] - 07:19 CET 22-12-2026

This version needs the modkit 1.1.0 or later. Update both.

### Added

- Every place of the crew: `Q` goes from the main gun to the hull machine gun or the commander's gun, `E` to the next weapon on the same mount.
- Cars and half-tracks steer with their wheels, towed guns are pushed and turned by their crew, and mortars and tripod guns are carried.
- Aircraft: a plane or a helicopter flies towards the aim point and fires its guns, rockets and missiles. `G` drops its bombs.
- `G` fires the smoke launchers of a tank. A soldier throws a grenade with it.
- `F`: a soldier gets into a vehicle or to a gun, and the control goes on with it. `F` again gets him out.
- Mortars and howitzers fire in a high arc and choose the charge for the range. A howitzer fires straight at a near point. The text line says when a point is out of range.
- The line of text says how many seconds the weapon still needs to load.
- A unit can be taken from the map. The camera goes down to it.
- A soldier in a vehicle can be selected: the control starts with the vehicle, at his place.
- Release files carry a build provenance attestation. Check one with `gh attestation verify FILE -R MattFor/graviteam-tactics-direct-control`.

### Changed

- The camera looks up and down much further, and stays above the ground.

### Fixed

- The menu, the map and the questions of the game work during direct control. The mouse was held in the middle of the screen, so the return to the main menu could not be clicked.
- A gunner or commander who stands in the open hatch goes inside, or out to his machine gun. His weapon did not obey before.
- A towed gun stays under control when its squad marches on. Its gunner was never ready to fire before.
- A machine gun in a pillbox aims and fires.
- Time goes back to normal speed when the control of a unit starts. Some missions speed a calm time up, and nobody can drive then.
- The driver and the gunners of a carrier stay in it. They got out with the squad before.
- A very long shell name is cut short. It could crash the game.

## [1.0.0] - 17:34 CET 19-12-2026

### Added

- Drive the selected tank with W A S D, aim with the mouse, fire with the mouse buttons. The camera follows it.
- A sight view, a choice of shell and an aim mark. The gunner allows for the drop of the shell.
- Move a soldier on foot: he walks, runs, lies down, aims and fires.
- Settings for the keys and the camera in `direct-control.ini`.

[1.4.0]: https://github.com/MattFor/graviteam-tactics-direct-control/releases/tag/v1.4.0
[1.3.0]: https://github.com/MattFor/graviteam-tactics-direct-control/releases/tag/v1.3.0
[1.2.1]: https://github.com/MattFor/graviteam-tactics-direct-control/releases/tag/v1.2.1
[1.2.0]: https://github.com/MattFor/graviteam-tactics-direct-control/releases/tag/v1.2.0
[1.1.0]: https://github.com/MattFor/graviteam-tactics-direct-control/releases/tag/v1.1.0
[1.0.0]: https://github.com/MattFor/graviteam-tactics-direct-control/releases/tag/v1.0.0
