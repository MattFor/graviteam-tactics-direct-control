// Direct Control: take over any vehicle, gun or soldier yourself. W A S D move, the mouse aims, the buttons fire.
#include "gtmod.h"

#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>

namespace
{
	const gtm_api* gt;

	struct
	{
		int   toggle, forward, back, left, right, brake, fire, fire_secondary, sight, shell, run, prone, seat, weapon, grenade, mount;
		float sensitivity, distance, height, zoom, soldier_distance, soldier_height;
	} keys;

	void* vehicle; // the player has a vehicle or a soldier, never both
	void* soldier;
	bool  prone;
	float yaw, pitch;
	float fov;       // the game's own field of view, to put back
	bool  sight;     // the view along the gun, zoomed in
	int   shell;     // 1 + the shell type the player chose, 0: the crew's choice
	float target[3]; // the point the player aims at
	int   place;     // of the crew, and the weapon of it, that the player has
	int   weapon;
	bool  covered;      // a menu or the map is over the battle: the player needs his mouse and keys there
	char  rider[64];    // the soldier who got into the vehicle with the player, or gets out of it now
	char  boarding[64]; // the vehicle he walks to
	bool  getting_out;
	void* looked_at; // the unit at the aim point

	void capture( int on )
	{
		for ( int vk : { keys.forward, keys.back, keys.left, keys.right, keys.brake, keys.fire, keys.fire_secondary, keys.sight, keys.shell, keys.run, keys.prone, keys.seat, keys.weapon, keys.grenade, keys.mount } )
		{
			gt->capture_key( vk, on );
			gt->key_pressed( vk ); // a press from before is not for this unit
		}
	}

	void release()
	{
		if ( vehicle || soldier )
		{
			gt->log( "direct-control: released" ); // the unit may be gone: no use of the pointer here
			gt->camera_fov( fov );
		}
		gt->vehicle_release();
		gt->soldier_release();
		capture( 0 );
		vehicle = soldier = nullptr;
		*rider = *boarding = 0;
		getting_out        = false;
	}

	// The next weapon of the crew the player can aim, or of one place only. False when there is no other.
	bool next_weapon( bool same_place )
	{
		gtm_place crew;
		int       places = 0;
		while ( !gt->vehicle_place( vehicle, places, &crew ) )
		{
			++places;
		}
		if ( same_place )
		{
			gt->vehicle_place( vehicle, place, &crew );
			gtm_weapon now, other;
			gt->vehicle_weapon( vehicle, place, weapon, &now );
			for ( int step = 1; step < crew.mounted; ++step )
			{
				// tubes and twin barrels fire together: they are one weapon
				int index = ( weapon + step ) % crew.mounted;
				if ( !gt->vehicle_weapon( vehicle, place, index, &other ) && strcmp( other.name, now.name ) && !gt->vehicle_use( place, index ) )
				{
					weapon = index;
					return true;
				}
			}
			return false;
		}
		for ( int step = 1; step < places; ++step )
		{
			int index = ( place + step ) % places;
			if ( !gt->vehicle_place( vehicle, index, &crew ) && crew.mounted > 0 && !gt->vehicle_use( index, 0 ) )
			{
				place  = index;
				weapon = 0;
				return true;
			}
		}
		return false;
	}

	// Fires the smoke or grenade launchers that no turret carries.
	void launch()
	{
		gtm_place  crew;
		gtm_weapon launcher;
		for ( int i = 0; !gt->vehicle_place( vehicle, i, &crew ); ++i )
		{
			for ( int n = crew.mounted; crew.manned && n < crew.weapons; ++n )
			{
				// the rounds do not count the one in the tube
				if ( !gt->vehicle_weapon( vehicle, i, n, &launcher ) && ( launcher.loaded || launcher.rounds > 0 ) && !gt->vehicle_fire( i, n ) )
				{
					return;
				}
			}
		}
	}

	// "wp_mgunner" in words
	const char* place_name( const char* name )
	{
		static const char* const names[][2] = { { "wp_gunner", "gunner" }, { "wp_mgunner", "machine gunner" }, { "wp_hgunner", "hull gunner" }, { "wp_commander", "commander" }, { "wp_loader", "loader" }, { "wp_radioman", "radio operator" }, { "wp_radist", "radio operator" }, { "wp_driver", "driver" }, { "wp_pilot", "pilot" }, { "wp_shturm", "navigator" } };
		for ( auto& pair : names )
		{
			if ( !strcmp( name, pair[0] ) )
			{
				return pair[1];
			}
		}
		return !strncmp( name, "wp_", 3 ) ? name + 3 : name;
	}

	bool take( void* unit )
	{
		void*             v = gt->vehicle_of( unit );
		gtm_vehicle_state state;
		gtm_soldier_state man;
		if ( v && gt->unit_is_players( v ) && !gt->vehicle_state( v, &state ) && !gt->vehicle_take( v ) )
		{
			vehicle = v;
			yaw     = atan2f( state.forward[0], state.forward[2] );
			// a soldier in it: his own place when he has a weapon there, else the main gun
			gtm_place crew;
			int       seat = gt->vehicle_seat( unit );
			place = weapon = 0;
			while ( !gt->vehicle_place( v, place, &crew ) && ( seat >= 0 ? place != seat : strcmp( crew.name, "wp_gunner" ) ) )
			{
				++place;
			}
			if ( gt->vehicle_place( v, place, &crew ) || !crew.mounted || gt->vehicle_use( place, 0 ) )
			{
				place = -1;
				for ( int i = 0; place < 0 && !gt->vehicle_place( v, i, &crew ); ++i )
				{
					place = crew.mounted && !strcmp( crew.name, "wp_gunner" ) && !gt->vehicle_use( i, 0 ) ? i : -1;
				}
				for ( int i = 0; place < 0 && !gt->vehicle_place( v, i, &crew ); ++i )
				{
					place = crew.mounted && !gt->vehicle_use( i, 0 ) ? i : -1;
				}
			}
		}
		else if ( !v && unit && gt->unit_is_players( unit ) && !gt->soldier_state( unit, &man ) && !gt->soldier_take( unit ) )
		{
			soldier = unit;
			yaw     = man.yaw;
			prone   = man.prone;
		}
		else
		{
			return false;
		}
		pitch = -0.1f;
		// down to the unit at once: from the map too
		float* position = vehicle ? state.position : man.position;
		float  eye[3]   = { position[0], position[1] + keys.height, position[2] };
		gt->camera_set( eye, yaw, pitch );
		fov   = gt->camera_fov( 0 );
		sight = false;
		shell = 0;
		int dx, dy;
		gt->mouse_delta( &dx, &dy ); // drop what the mouse did before
		capture( 1 );
		covered   = false;
		looked_at = nullptr;
		*boarding = *rider = 0;
		gt->log( "direct-control: took %s", gt->unit_name( soldier ? soldier : vehicle ) );
		return true;
	}

	// F: the soldier gets into what he looks at or stands beside, or the player's man gets out.
	void mount( void* near_unit )
	{
		if ( soldier )
		{
			gtm_soldier_state man;
			gt->soldier_state( soldier, &man );
			auto board = [&]( void* v ) {
				if ( !gt->unit_is_players( v ) || gt->soldier_mount( soldier, v, -1 ) )
				{
					return false;
				}
				char name[64];
				snprintf( name, sizeof name, "%s", gt->unit_name( soldier ) );
				release();
				strcpy( rider, name );
				snprintf( boarding, sizeof boarding, "%s", gt->unit_name( v ) );
				return true;
			};
			if ( gt->vehicle_kind( near_unit ) >= 0 )
			{
				board( near_unit );
				return;
			}
			// the nearest with a free place: from near to far
			float tried = -1, nearest;
			do
			{
				void* best = nullptr;
				nearest    = 15;
				for ( int i = 0; void* v = gt->unit_at( "i_techn", i ); ++i )
				{
					gtm_vehicle_state s;
					if ( !gt->vehicle_state( v, &s ) )
					{
						float away = hypotf( s.position[0] - man.position[0], s.position[2] - man.position[2] );
						if ( away > tried && away < nearest )
						{
							nearest = away;
							best    = v;
						}
					}
				}
				tried = nearest;
				if ( best && board( best ) )
				{
					return;
				}
			} while ( nearest < 15 );
			return;
		}
		// the man who came with the player, else the one at the place in use, else the first of the crew
		void*     man  = *rider ? gt->find( "i_human", rider ) : nullptr;
		gtm_place crew = {};
		if ( gt->vehicle_seat( man ) < 0 )
		{
			man = !gt->vehicle_place( vehicle, place, &crew ) ? crew.soldier : nullptr;
			for ( int i = 0; !man && !gt->vehicle_place( vehicle, i, &crew ); ++i )
			{
				man = crew.soldier;
			}
		}
		if ( man && !gt->soldier_dismount( man ) )
		{
			snprintf( rider, sizeof rider, "%s", gt->unit_name( man ) );
			getting_out = true;
		}
	}

	// Runs once a frame, before the game moves its camera.
	void frame( void*, void*, void* )
	{
		if ( *boarding && !vehicle && !soldier )
		{
			// the vehicle obeys once a fit man is aboard
			char  name[64];
			void* v = gt->find( "i_techn", boarding );
			strcpy( name, rider );
			if ( gt->vehicle_seat( gt->find( "i_human", name ) ) < 0 )
			{
				*boarding = 0;
			}
			else if ( take( v ) )
			{
				strcpy( rider, name );
			}
		}
		if ( vehicle || soldier )
		{
			// the menu, the map and the questions need the mouse and the keys: hold the unit and hand them over
			bool now = !gt->in_battle();
			if ( now != covered )
			{
				capture( !now );
				gt->key_pressed( keys.toggle );
				looked_at            = nullptr;
				covered              = now;
				gtm_vehicle_input in = {};
				gtm_soldier_input go = {};
				go.prone             = prone;
				vehicle ? gt->vehicle_input( &in ) : gt->soldier_input( &go );
				gt->camera_fov( now ? fov : sight ? fov / keys.zoom
				                                  : fov );
				int dx, dy;
				gt->mouse_delta( &dx, &dy );
			}
			if ( covered )
			{
				return;
			}
		}
		if ( gt->key_pressed( keys.toggle ) )
		{
			vehicle || soldier ? release() : ( void )take( gt->selected() );
		}
		gtm_vehicle_state state;
		gtm_soldier_state man;
		if ( !vehicle && !soldier )
		{
			return;
		}
		// a soldier who dies or mounts a vehicle goes back to the game
		if ( vehicle ? gt->vehicle_taken() != vehicle || gt->vehicle_state( vehicle, &state ) || ( !state.alive && !getting_out ) : gt->soldier_taken() != soldier || gt->soldier_state( soldier, &man ) || !man.alive || !man.on_foot )
		{
			release();
			return;
		}
		if ( getting_out )
		{
			// once he is out the player goes on with him
			void*             man = gt->find( "i_human", rider );
			gtm_soldier_state out;
			if ( !man || gt->soldier_state( man, &out ) || !out.alive )
			{
				getting_out = false;
			}
			else if ( out.on_foot && out.able )
			{
				release();
				take( man );
				return;
			}
		}

		if ( gt->key_pressed( keys.mount ) )
		{
			mount( looked_at );
			if ( !vehicle || gt->vehicle_state( vehicle, &state ) )
			{
				return;
			}
		}
		if ( vehicle && gt->key_pressed( keys.seat ) && next_weapon( false ) )
		{
			shell = 0;
		}
		if ( vehicle && gt->key_pressed( keys.weapon ) && next_weapon( true ) )
		{
			shell = 0;
		}
		if ( gt->key_pressed( keys.grenade ) )
		{
			vehicle ? launch() : ( void )gt->soldier_throw( target );
		}
		if ( gt->key_pressed( keys.sight ) )
		{
			sight = !sight;
		}
		if ( gt->key_pressed( keys.prone ) )
		{
			prone = !prone;
		}
		if ( vehicle && gt->key_pressed( keys.shell ) )
		{
			// the next type that fits the main gun and has rounds
			gtm_shell type;
			int       count = 0;
			while ( !gt->vehicle_shell( vehicle, count, &type ) )
			{
				++count;
			}
			for ( int step = 1; step <= count; ++step )
			{
				int index = ( ( shell ? shell - 1 : state.shell ) + step ) % count;
				if ( !gt->vehicle_shell( vehicle, index, &type ) && type.main && type.rounds > 0 )
				{
					shell = index + 1;
					break;
				}
			}
		}

		float angle = sight ? fov / keys.zoom : fov;
		gt->camera_fov( angle );
		int dx, dy;
		gt->mouse_delta( &dx, &dy );
		yaw += ( float )dx * keys.sensitivity * angle / fov;
		pitch -= ( float )dy * keys.sensitivity * angle / fov;
		// up to where guns against aircraft and mortars point
		pitch = std::clamp( pitch, -1.2f, 1.3f );

		// the camera looks along the aim line: from behind a point above the turret or the soldier's head,
		// or from that point in the sight view
		float* position = vehicle ? state.position : man.position;
		bool   flies    = vehicle && gt->vehicle_kind( vehicle ) >= GTM_PLANE;
		float  height   = vehicle ? keys.height : man.prone ? 0.5f
		                                                    : keys.soldier_height;
		float  look[3]  = { sinf( yaw ) * cosf( pitch ), sinf( pitch ), cosf( yaw ) * cosf( pitch ) };
		float  pivot[3] = { position[0], position[1] + height, position[2] };
		float  back     = sight ? 0 : vehicle ? keys.distance * ( flies ? 2.5f : 1.0f )
		                                      : keys.soldier_distance;
		// the ground behind a camera that looks up: stay in front of it
		float behind[3] = { -look[0], -look[1], -look[2] }, wall[3];
		if ( back > 0 && gt->ground_hit( pivot, behind, wall ) )
		{
			back = std::min( back, std::max( hypotf( hypotf( wall[0] - pivot[0], wall[1] - pivot[1] ), wall[2] - pivot[2] ) - 0.5f, 0.5f ) );
		}
		float eye[3] = { pivot[0] - look[0] * back, pivot[1] - look[1] * back, pivot[2] - look[2] * back };
		gt->camera_set( eye, yaw, pitch );

		// the game's own cursor stays in the middle of the screen and marks the aim point
		if ( HWND window = GetActiveWindow() )
		{
			RECT area;
			GetClientRect( window, &area );
			POINT middle = { area.right / 2, area.bottom / 2 };
			ClientToScreen( window, &middle );
			SetCursorPos( middle.x, middle.y );
		}

		looked_at   = gt->ray_hit( pivot, look, vehicle ? vehicle : soldier, target );
		float ahead = ( float )( gt->key_down( keys.forward ) - gt->key_down( keys.back ) );
		float side  = ( float )( gt->key_down( keys.right ) - gt->key_down( keys.left ) );
		if ( soldier )
		{
			// he goes where the camera looks
			gtm_soldier_input in = {};
			in.move[0]           = sinf( yaw ) * ahead + cosf( yaw ) * side;
			in.move[2]           = cosf( yaw ) * ahead - sinf( yaw ) * side;
			in.run               = gt->key_down( keys.run );
			in.prone             = prone;
			in.aim               = 1;
			in.fire              = gt->key_down( keys.fire );
			memcpy( in.target, target, sizeof target );
			gt->soldier_input( &in );
			return;
		}
		gtm_vehicle_input in = {};
		in.throttle          = ahead;
		in.steer             = side;
		in.brake             = ( float )gt->key_down( keys.brake );
		if ( flies )
		{
			in.brake -= ( float )gt->key_down( keys.run ); // a helicopter climbs and goes down
		}
		in.aim            = 1;
		in.fire           = gt->key_down( keys.fire );
		in.fire_secondary = gt->key_down( keys.fire_secondary );
		in.shell          = shell;
		memcpy( in.target, target, sizeof target );
		gt->vehicle_input( &in );
	}

	void ticks( float x, float y, uint32_t colour )
	{
		for ( int i = 0; i < 4; ++i )
		{
			float dx = i == 0 ? -1.0f : i == 1 ? 1.0f
			                                   : 0.0f,
				  dy = i == 2 ? -1.0f : i == 3 ? 1.0f
				                               : 0.0f;
			gt->draw_line( x + dx * 6, y + dy * 6, x + dx * 18, y + dy * 18, 1.5f, colour );
		}
	}

	// Runs while the engine draws the frame, after the game's own interface.
	void hud( void*, void*, void* )
	{
		gtm_vehicle_state s;
		gtm_soldier_state man;
		int               w, h;
		gt->draw_size( &w, &h );
		if ( covered )
		{
			return;
		}
		const uint32_t colour = 0xffffe0a0;
		char           text[256];
		// the aim mark: four ticks around the middle of the screen
		float x = ( float )w / 2, y = ( float )h / 2;
		if ( soldier && w && !gt->soldier_state( soldier, &man ) )
		{
			ticks( x, y, colour );
			gtm_weapon grenades;
			char       more[48] = "";
			if ( !gt->soldier_weapon( soldier, 1, &grenades ) && grenades.rounds > 0 )
			{
				snprintf( more, sizeof more, "   %s: %d", grenades.name, grenades.rounds );
			}
			snprintf( text, sizeof text, "%s: %d   %s%s%s%s", man.weapon, man.rounds, man.loaded ? "loaded" : "loading", more, prone ? "   prone" : "", man.able ? "" : "   does not obey" );
			gt->draw_text( 24, h * 4 / 5, colour, text );
		}
		if ( !vehicle || !w || gt->vehicle_state( vehicle, &s ) )
		{
			return;
		}
		ticks( x, y, colour );
		// the gun mark: a square where a shell goes now, at the range of the aim point
		float range = 0, point[3];
		for ( int i = 0; i < 3; ++i )
		{
			range += ( target[i] - s.muzzle[i] ) * ( target[i] - s.muzzle[i] );
		}
		range = sqrtf( range );
		for ( int i = 0; i < 3; ++i )
		{
			point[i] = s.muzzle[i] + s.gun_forward[i] * range;
		}
		point[1] -= std::max( s.drop, 0.0f );
		if ( s.shell >= 0 && gt->screen_point( point, &x, &y ) )
		{
			const float r = 9;
			gt->draw_line( x - r, y - r, x + r, y - r, 1.5f, colour );
			gt->draw_line( x + r, y - r, x + r, y + r, 1.5f, colour );
			gt->draw_line( x + r, y + r, x - r, y + r, 1.5f, colour );
			gt->draw_line( x - r, y + r, x - r, y - r, 1.5f, colour );
		}
		char      gun[96] = "", load[24] = "loading";
		gtm_shell type, next;
		if ( s.reload >= 1 )
		{
			snprintf( load, sizeof load, "loading %.0f s", s.reload );
		}
		if ( !gt->vehicle_shell( vehicle, s.shell, &type ) )
		{
			// snprintf counts what it cut off too
			int  length = std::min( snprintf( gun, sizeof gun, "   %s: %d   %s", type.name, type.rounds, s.loaded ? "loaded" : load ), ( int )sizeof gun - 1 );
			bool other  = shell && shell - 1 != s.shell && !gt->vehicle_shell( vehicle, shell - 1, &next );
			snprintf( gun + length, sizeof gun - ( size_t )length, other ? "   next %s" : "", next.name );
		}
		gtm_place  crew     = {};
		gtm_weapon now      = {};
		char       post[80] = "";
		if ( !gt->vehicle_place( vehicle, place, &crew ) && !gt->vehicle_weapon( vehicle, place, weapon, &now ) )
		{
			const char* ready = crew.manned ? ( s.gunner ? "" : " not ready" ) : " missing";
			snprintf( post, sizeof post, "%s%s   %s   ", place_name( crew.name ), ready, now.name );
		}
		int  kind       = gt->vehicle_kind( vehicle );
		char motion[48] = "";
		if ( kind < GTM_GUN )
		{
			snprintf( motion, sizeof motion, "%.0f km/h   gear %d   %s", fabsf( s.speed ) * 3.6f, s.gear, s.driver ? "" : "no driver   " );
		}
		else if ( kind > GTM_GUN )
		{
			snprintf( motion, sizeof motion, "%.0f km/h   ", fabsf( s.speed ) * 3.6f );
		}
		snprintf( text, sizeof text, "%s%s%.0f m%s%s", motion, post, range, s.drop < 0 ? " out of range" : "", gun );
		gt->draw_text( 24, h * 4 / 5, colour, text );
	}

	// direct-control take [UNIT] | release | look YAW PITCH | state [UNIT]
	void command( const char* args, char* reply, size_t size, void* )
	{
		char verb[16] = "", name[64] = "";
		sscanf( args, "%15s %63s", verb, name );
		if ( !strcmp( verb, "take" ) )
		{
			release();
			void* unit = !*name ? gt->selected() : gt->find( "i_techn", name ) ? gt->find( "i_techn", name )
			                                                                   : gt->find( "i_human", name );
			snprintf( reply, size, take( unit ) ? "ok" : "error: not a unit of the player's side that obeys" );
		}
		else if ( !strcmp( verb, "release" ) )
		{
			release();
			snprintf( reply, size, "ok" );
		}
		else if ( !strcmp( verb, "look" ) )
		{
			// for scripts: the mouse gives no exact angle
			sscanf( args, "%*s %f %f", &yaw, &pitch );
			snprintf( reply, size, "ok" );
		}
		else
		{
			gtm_vehicle_state s;
			void*             v = *name ? gt->find( "i_techn", name ) : soldier ? nullptr
			                                                  : vehicle         ? gt->vehicle_taken()
			                                                                    : gt->vehicle_of( gt->selected() );
			gtm_soldier_state man;
			void*             one = *name ? gt->find( "i_human", name ) : soldier ? gt->soldier_taken()
			                                                                      : gt->selected();
			if ( !v && !gt->soldier_state( one, &man ) )
			{
				snprintf( reply, size, "%s taken %d pos %.1f %.1f %.1f yaw %.3f health %.2f alive %d on_foot %d able %d prone %d aimed %d loaded %d rounds %d shots %d weapon %s aim %.1f %.1f %.1f", gt->unit_name( one ), one == soldier, man.position[0], man.position[1], man.position[2], man.yaw, man.health, man.alive, man.on_foot, man.able, man.prone, man.aimed, man.loaded, man.rounds, man.shots, man.weapon, target[0], target[1], target[2] );
				return;
			}
			if ( gt->vehicle_state( v, &s ) )
			{
				snprintf( reply, size, "error: no vehicle or soldier" );
				return;
			}
			snprintf( reply, size, "%s taken %d covered %d kind %d place %d weapon %d pos %.1f %.1f %.1f heading %.3f speed %.2f gear %d rpm %.0f turret %.3f gun %.3f loaded %d reload %.1f rounds %d shots %d shell %d driver %d gunner %d drop %.1f aim %.1f %.1f %.1f", gt->unit_name( v ), v == vehicle, covered, gt->vehicle_kind( v ), v == vehicle ? place : -1, v == vehicle ? weapon : -1, s.position[0], s.position[1], s.position[2], atan2f( s.forward[0], s.forward[2] ), s.speed, s.gear, s.rpm, s.turret, s.gun, s.loaded, s.reload, s.rounds, s.shots, s.shell, s.driver, s.gunner, s.drop, target[0], target[1], target[2] );
		}
	}

	int key( const char* path, const char* name, int fallback )
	{
		return ( int )GetPrivateProfileIntA( "keys", name, fallback, path );
	}

	float number( const char* path, const char* name, const char* fallback )
	{
		char text[32];
		GetPrivateProfileStringA( "camera", name, fallback, text, sizeof text, path );
		return strtof( text, nullptr );
	}
} // namespace

BOOL WINAPI DllMain( HINSTANCE instance, DWORD reason, void* )
{
	if ( reason == DLL_PROCESS_ATTACH )
	{
		// the settings file sits beside the DLL: direct-control.ini
		char path[MAX_PATH];
		GetModuleFileNameA( instance, path, sizeof path );
		strcpy( strrchr( path, '.' ), ".ini" );
		keys = {
			key( path, "toggle", VK_OEM_5 ), // the backslash key
			key( path, "forward", 'W' ),
			key( path, "back", 'S' ),
			key( path, "left", 'A' ),
			key( path, "right", 'D' ),
			key( path, "brake", VK_SPACE ),
			key( path, "fire", VK_LBUTTON ),
			key( path, "fire_secondary", VK_RBUTTON ),
			key( path, "sight", 'V' ),
			key( path, "shell", 'R' ),
			key( path, "run", VK_SHIFT ),
			key( path, "prone", 'C' ),
			key( path, "seat", 'Q' ),
			key( path, "weapon", 'E' ),
			key( path, "grenade", 'G' ),
			key( path, "mount", 'F' ),
			number( path, "sensitivity", "0.0025" ),
			number( path, "distance", "11" ),
			number( path, "height", "3.6" ),
			std::max( number( path, "zoom", "4" ), 1.0f ),
			number( path, "soldier_distance", "4" ),
			number( path, "soldier_height", "1.7" ),
		};
	}
	return TRUE;
}

int gtm_mod_init( const gtm_api* api )
{
	if ( api->version < 2 )
	{
		return 1;
	}
	gt = api;
	gt->on_message( "i_gamecam", "gamecam", "tick", GTM_BEFORE, frame, nullptr );
	gt->on_message( "i_cursor", "cursor", "render", GTM_AFTER, hud, nullptr );
	gt->add_command( "direct-control", "take [UNIT] | release | look YAW PITCH | state [UNIT]: take over a vehicle, a gun or a soldier of the player's side", command, nullptr );
	return 0;
}
