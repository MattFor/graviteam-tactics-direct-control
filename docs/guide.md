# Direct Control

Direct Control gives the player one friendly vehicle, gun, aircraft or soldier. The player drives the vehicle and aims
one of its weapons, and its crew does the rest: the driver shifts gears, the loader loads, and the other gunners fight
on. A soldier goes in the chosen direction and fires at the aim point.

## Controls

1. Select a unit in a battle. A soldier in a vehicle selects the vehicle, at his place when he has a weapon there.
2. Press `\` (backslash). The camera goes behind it.
3. Press `\` again to give it back. The game's AI has it again within a second, and a crew continues with its orders.

| Key                | Vehicle or gun                                                 | Soldier                            |
|--------------------|----------------------------------------------------------------|------------------------------------|
| `W` `S`            | Forward, reverse                                               | Go where the camera looks, or back |
| `A` `D`            | Turn. A tracked vehicle also turns on the spot                 | Go left, right                     |
| `Space`            | Brake                                                          |                                    |
| `Shift`            |                                                                | Sprint while it is held            |
| `C`                |                                                                | Lie down, stand up                 |
| Mouse              | Turn the camera. The weapon in use follows it                  | Turn the camera. He turns with it  |
| Left mouse button  | Fire the weapon in use                                         | Stop and fire his weapon           |
| Right mouse button | Fire the other weapon on the same mount                        | Aim: zoomed in, from his eyes      |
| `V`                | Sight view, through the sight of the weapon in use             | First person                       |
| `B`                | Commander's view, out of his hatch                             |                                    |
| `Z`                | Stronger magnification                                         | The same, while he aims            |
| `R`                | The next type of shell                                         |                                    |
| `Q`                | The next place of the crew that has a weapon                   |                                    |
| `E`                | The next weapon on the same mount                              |                                    |
| `G`                | Fire a smoke or grenade launcher, or drop a bomb               | Throw a grenade at the aim point   |
| `F`                | Get out: the soldier who got in, the man in use, or the driver | Get into a vehicle or to a gun     |
| `F1`               | Show the controls                                              | The same                           |

During direct control the game does not get the keys and buttons in the table. All other keys work as usual: pause, time
speed, orders for other units. While the menu or the map is open, the game has all keys and the mouse again, its
cursor shows, and the unit waits. The control can also start on the map: the camera goes down to the unit. Time goes back to normal speed
when the control starts.

## Kinds of units

- **Tanks and other tracked vehicles** turn on the spot. `Q` goes from the main gun to the hull machine gun, the
  commander's gun or a second turret. A machine gun that turns only a little on its turret takes the turret with it.
  The man goes into the open hatch or back inside, as his weapon needs it. That takes a few seconds.
- **Cars and half-tracks** need speed to turn.
- **Towed guns**: the crew pushes with `W` and `S` and turns the gun with `A` and `D`. It also turns the gun by itself
  when the aim point is past the traverse. The men first go to the trails, which takes a few seconds. They must be enough
  men.
- **Mortars and guns on a tripod**: the crew picks the weapon up and carries it 15 m at a time in the direction of
  the key. It turns the weapon towards the aim point. After a carry it needs about 20 seconds to set the weapon up.
- A gun or a mortar under control stays behind when its squad marches on.
- **Pillboxes** stay in place. Their machine gun turns as far as the opening lets it.
- **Rocket launchers** fire one tube after the other while the button is held.
- **Aircraft** fly towards the aim point. `W` and `S` change the speed, the left button fires the guns ahead, and `G`
  drops a bomb. Past the edge of the map a plane turns back by itself. A helicopter goes with `W` `A` `S` `D`, climbs
  with `Space` and goes down with `Shift`.
- **Soldiers** have one firearm and, most of them, grenades. With `F` a soldier goes to the vehicle or gun in the
  middle of the view, or to the nearest friendly one within 15 m, and takes a free place. The control goes on with that
  vehicle.

## Views

- **From behind** is the view at the start.
- **Sight** (`V`): the camera looks along the sight of the weapon and turns as fast as the gun does. The mark in the middle is
  the aim point. When the mouse goes farther than the gun, the gun and the view follow at the speed of the turret. A
  movement back stops them at once.
- **Commander** (`B`): the camera is at his hatch, and the gun stays where it is while the view turns. Hold the left
  mouse button to give the gunner a target: he turns the gun to the middle of the view and fires when it is on it.
- **First person of a soldier** (`V`): the camera is at his eyes, and his hands and his weapon are in view. The right mouse
  button aims in every view. An option lets each soldier start in first person.

## Aiming

- The four ticks are the aim point: the first unit, building, tree or piece of ground on the line from the camera. The
  number beside them is the range.
- The gunner raises the gun for that range and for the drop of the shell type in use. A mortar or a howitzer fires in a
  high arc, with the charge that reaches the point. A howitzer fires straight at a near point. `out of range` means that
  no charge reaches the point.
- The circle is where a shell hits at this moment. 95 of 100 shells hit inside it. It is red on an enemy unit and green
  on a friendly one. Wait until it sits on the ticks after a fast turn.
- To set the range by hand, choose `by the range marks` in the options. The gun then points straight at the middle
  of the sight, and each mark shows where a shell is after that range, in hundreds of metres. Lay the mark for the range
  on the target.

## Status panel

The panel is in the bottom left corner of the screen. From top to bottom it shows:

- The weapon in use, and a bar with the seconds until it is loaded. A missile can take three minutes. `nobody serves it`
  means that its place is empty, and `not ready` that the crew still carries it or sets it up.
- Each type of shell for it: the kind (AP, APCBC, APCR, HEAT, HE, Smoke, Canister), the name and the rounds. The type in
  use is green. After `R`, `next` stands beside the type the crew loads next. A round that is in the gun stays there:
  fire it, and the next round is of the new type.
- The vehicle from above, with its turret as it stands now. A part is grey when it is intact, yellow or orange when it is
  damaged and red when it is broken. The parts are the tracks or wheels, the transmission, the engine, the fuel tanks, the
  ammunition, the radio, the battery, the barrel, and the drives of the gun and the turret.
- The crew: `fit`, `hurt`, `badly hurt`, `dead` or `empty` for each place. The place in use is green.
- The broken and the damaged parts by name, the speed, the gear and the fuel.

For a soldier the panel shows his weapon with its rounds, his grenades and his health. `does not obey` means that he is
wounded or stunned.

A soldier turns to the aim point while he stays in place. He does not fire while he walks: the left button stops
him first.

## Options

Press `Insert` in a battle and choose the page `Direct Control`. The page changes each key, the views and the panel, and
saves them in `modkit/mods/direct-control.ini`. To change a key, choose it, press `Enter` and then the new key. `Delete`
instead of a new key leaves the control without one. Two controls on one key are red.

| Option                                | Value                                                         |
|---------------------------------------|---------------------------------------------------------------|
| The range in the sight view is set    | `by the gunner`, or `by the range marks`                      |
| Magnification, stronger magnification | How many times the sight view magnifies, without and with `Z` |
| Magnification when a soldier aims     | The same for the right mouse button                           |
| Soldiers start in first person        | The view when the control of a soldier starts                 |
| Mouse sensitivity                     | Radians of turn for one count of mouse movement               |
| Metres behind, metres above           | The camera behind a vehicle or a soldier                      |
| Status panel, size of the panel       | Hide the panel, or make it larger or smaller                  |
| Mark where the shell will hit         | The circle                                                    |

The game binds almost every key. Before the change of a control, make sure that the game does not use the new key in a
battle.

## Limits

- Only friendly units can be controlled.
- A vehicle without a driver does not move, and a weapon without a man does not aim or fire. A gun that has lost too
  many men cannot be pushed.
- A plane or helicopter without an order flies home after its release. The game gives it one flight in a battle, so
  it does not come back. Give it an order first, and it goes on with that.
- Bombs and rockets have no mark that shows where they fall.
- A soldier under control does not go to ground under fire as his squad does: he obeys the player. A wounded or stunned soldier does
  not obey until he is fit again.
- A soldier fires the first weapon he carries.
- Enemy units out of the friendly side's sight stay hidden, also from this camera.
- After the end of a battle, when the game shows its results, the mod waits and the units do not obey.

## Console

The mod adds one command to the modkit's
[console](https://github.com/MattFor/graviteam-tactics-modkit/blob/master/docs/console.md). `gtctl` is a tool of the
modkit:

```sh
gtctl cmd direct-control take tec_18882221    # take a unit by its name; without a name, the selected one
gtctl cmd direct-control look 0.5 -0.05       # turn the camera: yaw and pitch in radians
gtctl cmd direct-control state                # what the unit does now
gtctl cmd direct-control aim                  # the aim point, and where a shell hits now
gtctl cmd direct-control release
```

`tests/battle` plays the saved battle without a window and checks each control. `GT_UNIT` and `GT_SOLDIER` pick the
tank and the soldier by name; the test picks a German rifleman by default. For Mius-Front, set `GT_APP=312980`; for Steel Armor `GT_APP=286280`.
