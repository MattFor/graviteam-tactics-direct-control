# Changelog

## [Unreleased]

### Added

- Release files carry a build provenance attestation. Check one with `gh attestation verify FILE -R MattFor/graviteam-tactics-direct-control`.

### Fixed

- A very long shell name is cut short. It could crash the game.

## [1.0.0] - 17:34 CET 19-12-2026

### Added

- Drive the selected tank with W A S D, aim with the mouse, fire with the mouse buttons. The camera follows it.
- A sight view, a choice of shell and an aim mark. The gunner allows for the drop of the shell.
- Move a soldier on foot: he walks, runs, lies down, aims and fires.
- Settings for the keys and the camera in `direct-control.ini`.

[1.0.0]: https://github.com/MattFor/graviteam-tactics-direct-control/releases/tag/v1.0.0
