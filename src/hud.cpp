// What the player sees while he has a unit: the marks of the aim, the status panel and the list of the controls.
#include "direct-control.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <iterator>

using namespace dc;

namespace
{
	const uint32_t white = 0xffe6e6dc, dim = 0xff9a9a90, yellow = 0xffe8c84a, orange = 0xffe08a35, red = 0xffd9503c, green = 0xff9fc255;
	const uint32_t mark = 0xffffe0a0, back = 0xa0141612;

	float s; // the size of one unit of the panel in pixels: 1 on a screen of 1080 lines

	uint32_t colour_of( float level )
	{
		return level >= 1 ? red : level > 0.45f ? orange
		                : level > 0.05f         ? yellow
		                                        : 0xffb4b8a8;
	}

	const float foot = sizeof( void* ) == 4 ? 70 : 20; // Steel Armor, the 32-bit game, has a row of buttons down there

	// Text rows from top to bottom.
	struct rows
	{
		float x, y, width, size;

		void add( uint32_t left_colour, const char* left, uint32_t right_colour = 0, const char* right = nullptr )
		{
			gt->draw_string( x, y, size, left_colour, left );
			if ( right )
			{
				gt->draw_string( x + width - gt->text_width( size, right ), y, size, right_colour, right );
			}
			y += size * 1.25f;
		}
	};

	// What a player calls it. The game's texts call a capped shell AP, and smoke SMK.
	const char* kind_name( const gtm_shell_info& info )
	{
		static const char* const names[][2] = { { "SMK", "Smoke" }, { "FRAG", "Frag" }, { "CAN", "Canister" }, { "FL", "Flame" } };
		static const char* const capped[]   = { "M61", "M61A1", "M62", "M62A1", "M86" };
		for ( const char* shell : capped )
		{
			if ( !strcmp( info.short_name, shell ) )
			{
				return "APCBC";
			}
		}
		for ( auto& pair : names )
		{
			if ( !strcmp( info.kind, pair[0] ) )
			{
				return pair[1];
			}
		}
		return info.kind;
	}

	bool rides( const gtm_place& crew )
	{
		return !strncmp( crew.name, "wp_des", 6 ); // a passenger on the hull
	}

	void circle( float x, float y, float radius, float width, uint32_t colour )
	{
		const int corners = 24;
		for ( int i = 0; i < corners; ++i )
		{
			float a = 6.2831853f * ( float )i / corners, b = 6.2831853f * ( float )( i + 1 ) / corners;
			gt->draw_line( x + cosf( a ) * radius, y + sinf( a ) * radius, x + cosf( b ) * radius, y + sinf( b ) * radius, width, colour );
		}
	}

	void ticks( float x, float y, float from, float to, uint32_t colour )
	{
		static const float ways[4][2] = { { -1, 0 }, { 1, 0 }, { 0, 1 }, { 0, -1 } };
		for ( auto& way : ways )
		{
			gt->draw_line( x + way[0] * from, y + way[1] * from, x + way[0] * to, y + way[1] * to, 1.5f, colour );
		}
	}

	float distance( const float a[3], const float b[3] )
	{
		return hypotf( hypotf( a[0] - b[0], a[1] - b[1] ), a[2] - b[2] );
	}

	// Metres on a round scale for the range marks: every 200 m, and every 100 m for a slow shell.
	void range_marks()
	{
		float x, y, point[3], last = -1000;
		for ( int metres = 200; metres <= 3000; metres += 200 )
		{
			if ( gt->shell_path( vehicle, ( float )metres, point ) < 0 || !gt->screen_point( point, &x, &y ) )
			{
				return;
			}
			if ( y - last < 7 * s )
			{
				continue; // they would touch
			}
			last       = y;
			float wide = metres % 1000 ? 9 * s : 18 * s;
			gt->draw_line( x - wide, y, x + wide, y, 1.5f, mark );
			char text[8];
			snprintf( text, sizeof text, "%d", metres / 100 );
			gt->draw_string( x + wide + 5 * s, y - 8 * s, 15 * s, mark, text );
		}
	}

	void aim_marks( const gtm_vehicle_state& state, int w, int h )
	{
		float x = ( float )w / 2, y = ( float )h / 2, hit_x, hit_y, hit[3], spread = 0;
		void* unit     = nullptr;
		bool  by_marks = view == VIEW_SIGHT && set.ranging != 0;
		gt->screen_point( target, &x, &y );
		if ( by_marks )
		{
			range_marks();
		}
		// where the player looks
		view == VIEW_SIGHT ? ticks( x, y, 14 * s, 70 * s, mark ) : ticks( x, y, 6 * s, 18 * s, mark );
		if ( view == VIEW_SIGHT )
		{
			gt->draw_rect( x - 1, y - 1, 2, 2, mark );
		}
		// where the shell goes now: the circle takes 95 of 100 shells
		if ( set.impact != 0 && state.shell >= 0 && gt->shell_hit( vehicle, hit, &unit, &spread ) && gt->screen_point( hit, &hit_x, &hit_y ) )
		{
			float eye[3], ahead[3];
			gt->camera_get( eye, ahead );
			float    size   = spread / std::max( distance( eye, hit ), 1.0f ) * ( float )h / ( 2 * tanf( gt->camera_fov( 0 ) / 2 ) );
			uint32_t colour = unit && !gt->unit_is_players( unit ) ? red : unit ? green
			                                                                    : mark;
			circle( hit_x, hit_y, std::clamp( size, 4 * s, ( float )h / 4 ), 1.5f, colour );
		}
		char text[32];
		snprintf( text, sizeof text, state.drop < 0 ? "%.0f m, out of range" : "%.0f m", ( double )distance( state.muzzle, target ) );
		// left of the range marks
		gt->draw_string( by_marks ? x - 24 * s - gt->text_width( 18 * s, text ) : x + 24 * s, y + 20 * s, 18 * s, state.drop < 0 ? red : mark, text );
	}

	// The vehicle from above, its front at the top: what is damaged has a colour.
	void silhouette( float x, float y, const gtm_vehicle_state& state, const float* level )
	{
		auto box = [&]( float left, float top, float width, float height, uint32_t colour ) { gt->draw_rect( x + left * s, y + top * s, width * s, height * s, colour ); };
		// a box of the hull that only shows when the vehicle has that part
		auto part = [&]( int index, float left, float top, float width, float height ) {
			if ( level[index] >= 0 )
			{
				box( left, top, width, height, 0xff20231c );
				box( left + 1, top + 1, width - 2, height - 2, colour_of( level[index] ) );
			}
		};
		int kind = gt->vehicle_kind( vehicle );
		if ( kind != GTM_GUN )
		{
			box( -26, -58, 52, 116, 0xff4c5142 );
			part( GTM_TRANSMISSION, -14, -54, 28, 10 );
			part( GTM_ENGINE, -14, 32, 28, 22 );
			part( GTM_FUEL_TANKS, -23, 32, 7, 22 );
			part( GTM_FUEL_TANKS, 16, 32, 7, 22 );
			part( GTM_AMMO_RACKS, -23, 4, 7, 22 );
			part( GTM_AMMO_RACKS, 16, 4, 7, 22 );
			part( GTM_RADIO, 15, -40, 8, 8 );
			part( GTM_BATTERY, -23, -40, 8, 8 );
			part( GTM_LEFT_TRACK, -40, -62, 12, 124 );
			part( GTM_RIGHT_TRACK, 28, -62, 12, 124 );
			for ( float top : { -52.0f, 28.0f } )
			{
				part( GTM_WHEELS, -36, top, 9, 24 );
				part( GTM_WHEELS, 27, top, 9, 24 );
			}
		}
		if ( state.shell >= 0 || level[GTM_BARREL] >= 0 )
		{
			// the turret turns with the real one
			float ahead_x = sinf( state.turret ), ahead_y = -cosf( state.turret );
			auto  bar = [&]( float from, float to, float width, uint32_t colour ) { gt->draw_line( x + ahead_x * from * s, y + ahead_y * from * s, x + ahead_x * to * s, y + ahead_y * to * s, width * s, colour ); };
			bar( 14, 74, 7, 0xff20231c );
			bar( 14, 73, 4, colour_of( level[GTM_BARREL] ) );
			bar( -19, 19, 38, 0xff20231c );
			bar( -17, 17, 34, level[GTM_TURRET_DRIVE] >= 0.05f ? colour_of( level[GTM_TURRET_DRIVE] ) : 0xff6a705c );
			bar( 8, 15, 14, colour_of( level[GTM_GUN_DRIVE] ) );
		}
		if ( level[GTM_FIRE] > 0 )
		{
			const float size = 20 * s;
			gt->draw_string( x - gt->text_width( size, "FIRE" ) / 2, y - size / 2, size, red, "FIRE" );
		}
	}

	void crew_rows( rows& r )
	{
		gtm_place         crew;
		gtm_soldier_state man;
		int               shown = 0;
		for ( int i = 0; shown < 9 && !gt->vehicle_place( vehicle, i, &crew ); ++i )
		{
			if ( rides( crew ) )
			{
				continue;
			}
			++shown;
			bool        there  = crew.soldier && !gt->soldier_state( crew.soldier, &man );
			const char* state  = !there ? "empty" : !man.alive           ? "dead"
			                              : !crew.manned && crew.mounted ? "not ready"
			                              : man.health < 0.5f            ? "badly hurt"
			                              : man.health < 0.95f           ? "hurt"
			                                                             : "fit";
			uint32_t    colour = !there || !man.alive ? red : man.health < 0.5f                              ? orange
			                                        : man.health < 0.95f || ( !crew.manned && crew.mounted ) ? yellow
			                                                                                                 : dim;
			char        name[40];
			snprintf( name, sizeof name, "%s", place_name( crew.name ) );
			name[0] = ( char )( name[0] >= 'a' && name[0] <= 'z' ? name[0] - 32 : name[0] );
			r.add( i == place ? green : white, name, colour, state );
		}
	}

	// One line that says what is broken, and the worst first.
	void damage_row( rows& r, const float* level )
	{
		static const char* const names[GTM_PARTS] = { "engine", "transmission", "left track", "right track", "wheels", "barrel", "gun drive", "turret drive", "optics", "radio", "fuel tanks", "ammunition", "battery", "autoloader", "fire" };
		char                     text[2][96]      = { "", "" };
		for ( int i = 0; i < GTM_FIRE; ++i )
		{
			char* list = text[level[i] < 1];
			if ( level[i] > 0.05f )
			{
				size_t used = strlen( list );
				snprintf( list + used, sizeof text[0] - used, "%s%s", used ? ", " : "", names[i] );
			}
		}
		for ( int hurt = 0; hurt < 2; ++hurt )
		{
			char line[128];
			if ( *text[hurt] )
			{
				snprintf( line, sizeof line, "%s: %s", hurt ? "Damaged" : "Broken", text[hurt] );
				r.add( hurt ? yellow : red, line );
			}
		}
	}

	void vehicle_panel( const gtm_vehicle_state& state, int h )
	{
		float level[GTM_PARTS];
		if ( gt->vehicle_damage( vehicle, level, GTM_PARTS ) )
		{
			return;
		}
		const float unit = s;
		s *= set.panel_size;
		const float pad = 12 * s, width = 380 * s, size = 18 * s, line = size * 1.25f;

		// the rows first, to know the height
		int            broken = 0, hurt = 0, places = 0, types = 0;
		gtm_place      crew;
		gtm_shell      type;
		gtm_shell_info info;
		for ( int i = 0; i < GTM_FIRE; ++i )
		{
			broken |= level[i] >= 1;
			hurt |= level[i] > 0.05f && level[i] < 1;
		}
		for ( int i = 0; !gt->vehicle_place( vehicle, i, &crew ); ++i )
		{
			places += !rides( crew );
		}
		for ( int i = 0; !gt->vehicle_shell( vehicle, i, &type ); ++i )
		{
			types += type.main;
		}
		const float middle = std::max( 160 * s, ( float )std::min( places, 9 ) * line );
		const float height = 2 * pad + ( float )( 3 + types + broken + hurt ) * line + middle + 10 * s;
		const float left = 20 * s, top = ( float )h - foot * s - height;
		gt->draw_rect( left, top, width, height, back );
		rows r{ left + pad, top + pad, width - 2 * pad, size };

		// the weapon, its load and its ammunition
		gtm_weapon   now = {};
		char         text[96], right[48];
		static int   timed;
		static float whole; // seconds of the load that runs
		if ( !gt->vehicle_place( vehicle, place, &crew ) && !gt->vehicle_weapon( vehicle, place, weapon, &now ) )
		{
			bool ready = state.loaded && state.gunner;
			whole      = state.loaded || timed != state.shots ? 0 : std::max( whole, state.reload );
			timed      = state.shots;
			snprintf( right, sizeof right, state.loaded           ? state.gunner ? "loaded" : crew.manned ? "not ready"
			                                                                                              : "nobody serves it"
			                               : state.reload >= 0.1f ? "loading %.1f s"
			                                                      : "loading",
			          ( double )state.reload );
			r.add( white, now.name, ready ? green : yellow, right );
			gt->draw_rect( r.x, r.y - 2 * s, r.width, 3 * s, 0xff3a3e34 );
			gt->draw_rect( r.x, r.y - 2 * s, r.width * ( state.loaded ? 1 : whole > 0 ? std::clamp( 1 - state.reload / whole, 0.0f, 1.0f )
			                                                                          : 0 ),
			               3 * s,
			               ready ? green : yellow );
			r.y += 5 * s;
		}
		int next = shell && shell - 1 != state.shell ? shell - 1 : -1;
		for ( int i = 0; !gt->vehicle_shell( vehicle, i, &type ); ++i )
		{
			if ( !type.main || gt->vehicle_shell_info( vehicle, i, &info ) )
			{
				continue;
			}
			uint32_t colour = i == state.shell ? green : type.rounds ? white
			                                                         : dim;
			snprintf( right, sizeof right, i == next ? "next   %d" : "%d", type.rounds );
			gt->draw_string( r.x + 76 * s, r.y, size, colour, info.short_name );
			r.add( colour, kind_name( info ), i == next ? yellow : colour, right );
		}
		r.y += 5 * s;

		// the vehicle and its crew side by side
		float below = r.y + middle;
		silhouette( r.x + 58 * s, r.y + middle / 2, state, level );
		rows people{ r.x + 130 * s, r.y, r.width - 130 * s, size };
		crew_rows( people );
		r.y = below;
		damage_row( r, level );

		int   kind = gt->vehicle_kind( vehicle );
		float fuel = gt->vehicle_fuel( vehicle );
		snprintf( right, sizeof right, fuel >= 0 ? "fuel %.0f %%" : "", ( double )fuel * 100 );
		kind == GTM_GUN ? ( void )snprintf( text, sizeof text, "%s", "" ) : kind < GTM_GUN && state.driver ? ( void )snprintf( text, sizeof text, "%.0f km/h   gear %d", ( double )fabsf( state.speed ) * 3.6, state.gear )
		                                                                                                   : ( void )snprintf( text, sizeof text, "%.0f km/h%s", ( double )fabsf( state.speed ) * 3.6, kind < GTM_GUN ? "   no driver" : "" );
		r.add( kind < GTM_GUN && !state.driver ? red : white, text, fuel < 0.15f ? red : dim, right );
		char key[32];
		gt->key_name( ( int )set.help, key, sizeof key );
		snprintf( text, sizeof text, "%s: controls", key );
		r.add( dim, text );
		s = unit;
	}

	void soldier_panel( const gtm_soldier_state& man, int h )
	{
		const float unit = s;
		s *= set.panel_size;
		const float pad = 12 * s, width = 300 * s, size = 18 * s, line = size * 1.25f;
		gtm_weapon  grenades;
		bool        throws = !gt->soldier_weapon( soldier, 1, &grenades ) && grenades.rounds > 0;
		const float height = 2 * pad + ( throws ? 5 : 4 ) * line, left = 20 * s, top = ( float )h - foot * s - height;
		gt->draw_rect( left, top, width, height, back );
		rows r{ left + pad, top + pad, width - 2 * pad, size };
		char right[48], key[32], text[48];
		snprintf( right, sizeof right, "%d", man.rounds );
		r.add( white, man.weapon, white, right );
		r.add( dim, "Weapon", man.loaded ? green : yellow, man.loaded ? "loaded" : "loading" );
		if ( throws )
		{
			snprintf( right, sizeof right, "%d", grenades.rounds );
			r.add( white, grenades.name, white, right );
		}
		r.add( man.health < 0.5f ? orange : man.health < 0.95f ? yellow
		                                                       : dim,
		       man.health < 0.5f ? "Badly hurt" : man.health < 0.95f ? "Hurt"
		                                                             : "Fit",
		       man.able ? dim : red,
		       man.able ? prone ? "lies" : "stands" : "does not obey" );
		gt->key_name( ( int )set.help, key, sizeof key );
		snprintf( text, sizeof text, "%s: controls", key );
		r.add( dim, text );
		s = unit;
	}

	void controls( int w, int h )
	{
		const struct
		{
			float       key;
			const char* action;
			int         who; // 1 a vehicle, 2 a soldier, 3 both
		} list[] = {
			{ set.toggle, "release the unit", 3 },
			{ set.forward, "forward", 3 },
			{ set.back, "back", 3 },
			{ set.left, "left", 3 },
			{ set.right, "right", 3 },
			{ set.brake, "brake", 1 },
			{ set.run, "run", 2 },
			{ set.prone, "lie down, stand up", 2 },
			{ set.fire, view == VIEW_COMMANDER ? "turn the gun here and fire" : "fire", 3 },
			{ set.fire_secondary, "other weapon on the mount", 1 },
			{ set.fire_secondary, "aim", 2 },
			{ set.shell, "next type of shell", 1 },
			{ set.seat, "next place of the crew", 1 },
			{ set.weapon, "next weapon of the place", 1 },
			{ set.grenade, "smoke launcher or bomb", 1 },
			{ set.grenade, "grenade", 2 },
			{ set.mount, "get out", 1 },
			{ set.mount, "get into a vehicle", 2 },
			{ set.sight, "sight", 1 },
			{ set.sight, "first person", 2 },
			{ set.commander, "commander's view", 1 },
			{ set.magnify, "stronger magnification", 1 },
			{ set.magnify, "stronger magnification when he aims", 2 },
			{ set.help, "hide this list", 3 },
		};
		int who = vehicle ? 1 : 2, count = 0;
		for ( auto& item : list )
		{
			count += ( item.who & who ) != 0;
		}
		const float pad = 12 * s, size = 18 * s, width = 440 * s;
		const float height = 2 * pad + ( float )( count + 1 ) * size * 1.25f;
		const float left = ( float )w - width - 20 * s, top = ( ( float )h - height ) / 2;
		gt->draw_rect( left, top, width, height, back );
		rows r{ left + pad, top + pad, width - 2 * pad, size };
		char key[32];
		for ( auto& item : list )
		{
			if ( item.who & who )
			{
				gt->key_name( ( int )item.key, key, sizeof key );
				r.add( green, key, white, item.action );
			}
		}
		r.add( dim, "Change them in the menu of the mods" );
	}
} // namespace

void dc::draw()
{
	gtm_vehicle_state state;
	gtm_soldier_state man;
	int               w, h;
	gt->draw_size( &w, &h );
	s = ( float )h / 1080;
	if ( !h )
	{
		return;
	}
	if ( soldier && !gt->soldier_state( soldier, &man ) )
	{
		ticks( ( float )w / 2, ( float )h / 2, 6 * s, 18 * s, mark );
		if ( set.panel != 0 )
		{
			soldier_panel( man, h );
		}
	}
	if ( vehicle && !gt->vehicle_state( vehicle, &state ) )
	{
		aim_marks( state, w, h );
		if ( set.panel != 0 )
		{
			vehicle_panel( state, h );
		}
	}
	if ( help )
	{
		controls( w, h );
	}
}
