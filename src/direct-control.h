// What the control code and the display share.
#pragma once

#include "gtmod.h"

#include <windows.h>

namespace dc
{
	enum view_kind
	{
		VIEW_BEHIND,
		VIEW_SIGHT,     // through the sight of the weapon in use; a soldier: first person
		VIEW_COMMANDER, // out of the commander's hatch: he looks around, and the gun stays where it is
	};

	// The values of the options menu. All are float: the modkit keeps them.
	struct options
	{
		float toggle  = VK_OEM_5; // the backslash key
		float forward = 'W', back = 'S', left = 'A', right = 'D', brake = VK_SPACE;
		float fire = VK_LBUTTON, fire_secondary = VK_RBUTTON, shell = 'R';
		float sight = 'V', commander = 'B', magnify = 'Z';
		float seat = 'Q', weapon = 'E', grenade = 'G', mount = 'F';
		float run = VK_SHIFT, prone = 'C';
		float help = VK_F1;

		float sensitivity = 0.0025f; // radians for one count of mouse movement
		float distance = 11, height = 3.6f, soldier_distance = 4, soldier_height = 1.7f;
		float zoom = 4, zoom_strong = 8, zoom_soldier = 2;
		float first_person = 0; // a soldier that the player takes starts in first person
		float ranging      = 0; // 0: the gunner sets the range, 1: the player aims with the range marks
		float panel = 1, panel_size = 1, impact = 1;
	};

	extern const gtm_api* gt;
	extern options        set;
	extern void*          vehicle; // the player has a vehicle or a soldier, never both
	extern void*          soldier;
	extern view_kind      view;
	extern bool           prone;
	extern bool           covered; // a menu or the map is over the battle
	extern bool           help;    // the list of the controls is on the screen
	extern int            place;   // of the crew, and the weapon of it, that the player has
	extern int            weapon;
	extern int            shell;     // 1 + the shell type the player chose, 0: the crew's choice
	extern float          target[3]; // the point the player looks at
	extern float          lay[3];    // the point the gun is laid on: the same, but for the commander's view

	const char* place_name( const char* name );
	void        draw(); // runs while the engine draws a frame, after the game's own interface
} // namespace dc
