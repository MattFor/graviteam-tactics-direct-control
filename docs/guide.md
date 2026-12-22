# Direct Control

Direct Control gives you one vehicle, gun, aircraft or soldier of your side. You drive the vehicle and aim one of its
weapons, and its crew does the rest: the driver shifts gears, the loader loads, and the other gunners fight on. A
soldier goes where you send him and fires where you aim.

## Controls

1. Select a unit in a battle. A soldier in a vehicle gives you the vehicle, at his place when he has a weapon there.
2. Press `\` (backslash). The camera goes behind it.
3. Press `\` again to give it back. The game's AI has it again within a second, and a crew continues with its orders.

| Key                | Vehicle or gun                                                   | Soldier                            |
|--------------------|------------------------------------------------------------------|------------------------------------|
| `W` `S`            | Forward, reverse                                                 | Go where the camera looks, or back |
| `A` `D`            | Turn. A tracked vehicle also turns on the spot                   | Go left, right                     |
| `Space`            | Brake                                                            |                                    |
| `Shift`            |                                                                  | Run while it is held               |
| `C`                |                                                                  | Lie down, stand up                 |
| Mouse              | Turn the camera. The weapon in use follows it                    | Turn the camera. He turns with it  |
| Left mouse button  | Fire the weapon in use                                           | Stop and fire his weapon           |
| Right mouse button | Fire the other weapon on the same mount                          |                                    |
| `Q`                | The next place of the crew that has a weapon                     |                                    |
| `E`                | The next weapon on the same mount                                |                                    |
| `G`                | Fire a smoke or grenade launcher, or drop a bomb                 | Throw a grenade at the aim point   |
| `F`                | Get out: the soldier who got in, the man you have, or the driver | Get into a vehicle or to a gun     |
| `V`                | Sight view: zoomed in, from the turret                           | The same, from his eyes            |
| `R`                | The next type of shell                                           |                                    |

While you have a unit, the game does not get the keys and buttons in the table. All other keys work as usual:
pause, time speed, orders for other units. When you open the menu or the map, the game has all keys and the mouse
again until you close it. Your unit waits. You can also take a unit from the map: the camera goes down to it.
Time goes back to normal speed when you take a unit.

## Kinds of units

- **Tanks and other tracked vehicles** turn on the spot. `Q` goes from the main gun to the hull machine gun, the
  commander's gun or a second turret. A machine gun that turns only a little on its turret takes the turret with it.
  The man goes into the open hatch or back inside, as his weapon needs it. That takes a few seconds.
- **Cars and half-tracks** need speed to turn.
- **Towed guns**: the crew pushes with `W` and `S` and turns the gun with `A` and `D`. It also turns the gun by itself
  when you aim past the traverse. The men first go to the trails, so give them a few seconds. They must be enough men.
- **Mortars and guns on a tripod**: the crew picks the weapon up and carries it 15 m at a time in the direction of
  the key. It turns the weapon towards your aim point. After a carry it needs about 20 seconds to set the weapon up.
- A gun or a mortar that you take stays behind when its squad marches on.
- **Pillboxes** stay in place. Their machine gun turns as far as the opening lets it.
- **Rocket launchers** fire one tube after the other while you hold the button.
- **Aircraft** fly towards the aim point. `W` and `S` change the speed, the left button fires the guns ahead, and `G`
  drops a bomb. Past the edge of the map a plane turns back by itself. A helicopter goes with `W` `A` `S` `D`, climbs
  with `Space` and goes down with `Shift`.
- **Soldiers** have one firearm and, most of them, grenades. With `F` a soldier goes to the vehicle or gun you look at,
  or the nearest one of your side within 15 m, and takes a free place. You then have that vehicle.

## Aiming

The marks in the middle of the screen show where you aim. The line of text shows what you aim with.

- The four ticks are the aim point: the first unit or piece of ground on the line from the camera.
- The gunner raises the gun for the range to that point and for the drop of the shell type in use. A mortar or a
  howitzer fires in a high arc, with the charge that reaches the point. A howitzer fires straight at a near point.
  `out of range` means that no charge reaches the point.
- The square is where a shell goes if you fire now. Wait until it sits on the ticks after a fast turn.
- The text shows speed, gear, the place of the crew you have and its weapon, the range to the aim point, the shell
  type in use with its rounds, and `loaded` or `loading` with the seconds left. A missile can take three minutes.
  `missing` means that nobody serves the weapon, and `not ready` that the crew still carries it or sets it up.
- After `R` the text also shows the type the crew loads next. A round that is in the gun stays there: fire it, and the
  next round is of the new type.
- For a soldier the text shows his weapon and its rounds, then his grenades. `does not obey` means that he is wounded or
  stunned.

A soldier turns to the aim point while he stays in place. He does not fire while he walks: the left button stops
him first.

## Settings

`modkit/mods/direct-control.ini` holds the keys and the camera. The game reads it at its start.

| Section    | Key                                                                      | Value                                                                                                 |
|------------|--------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------|
| `[keys]`   | `toggle` `forward` `back` `left` `right` `brake` `fire` `fire_secondary` | A [virtual-key code](https://learn.microsoft.com/windows/win32/inputdev/virtual-key-codes) in decimal |
| `[keys]`   | `sight` `shell` `run` `prone` `seat` `weapon` `grenade` `mount`          | The same                                                                                              |
| `[camera]` | `sensitivity`                                                            | Radians of turn for one count of mouse movement                                                       |
| `[camera]` | `distance` `height`                                                      | Metres behind the vehicle and above it                                                                |
| `[camera]` | `soldier_distance` `soldier_height`                                      | Metres behind a soldier, and the height of his eyes                                                   |
| `[camera]` | `zoom`                                                                   | How many times the sight view magnifies                                                               |

The game binds almost every key. Before you move a control to a new key, make sure the game does not use that key
in a battle.

## Limits

- You can take units of your own side only.
- A vehicle without a driver does not move, and a weapon without a man does not aim or fire. A gun that has lost too
  many men cannot be pushed.
- A plane or helicopter without an order flies home when you release it. The game gives it one flight in a battle, so
  it does not come back. Give it an order first, and it goes on with that.
- Bombs and rockets have no mark that shows where they fall.
- Your soldier does not go to ground under fire as his squad does: he obeys you. A wounded or stunned soldier does
  not obey until he is fit again.
- A soldier fires the first weapon he carries.
- The aim point treats a unit as a ball, so the ticks can catch a unit a little beside it.
- Units of the other side that your side does not see stay hidden, also from this camera.
- After the end of a battle, when the game shows its results, the mod waits and the units do not obey.

## Console

The mod adds one command to the modkit's
[console](https://github.com/MattFor/graviteam-tactics-modkit/blob/master/docs/console.md). `gtctl` is a tool of the
modkit:

```sh
gtctl cmd direct-control take tec_18882221    # take a unit by its name; without a name, the selected one
gtctl cmd direct-control look 0.5 -0.05       # turn the camera: yaw and pitch in radians
gtctl cmd direct-control state                # what the unit does now
gtctl cmd direct-control release
```

`tests/battle` plays the saved battle without a window and checks each control. `GT_UNIT` and `GT_SOLDIER` pick the
tank and the soldier by name; the test picks a German rifleman by default. For Mius-Front, set `GT_APP=312980`.
