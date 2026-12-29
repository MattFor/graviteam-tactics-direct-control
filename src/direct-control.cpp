// Direct Control: take over any vehicle, gun or soldier. W A S D move, the mouse aims, the buttons fire.
#include "direct-control.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <iterator>

namespace dc
{
	const gtm_api* gt;
	options        set;
	void*          vehicle;
	void*          soldier;
	view_kind      view;
	bool           prone, covered, help;
	int            place, weapon, shell;
	float          target[3], lay[3];
} // namespace dc

using namespace dc;

namespace
{
	float yaw, pitch;           // where the player looks
	float gun_yaw, gun_pitch;   // the middle of the sight view: where the gun shoots, without the steps of the simulation
	float lead_yaw, lead_pitch; // how far the aim point is ahead of the sight view while the gun still turns
	bool  gun_known;
	float fov;          // the game's own field of view, to put back
	bool  strong;       // the higher magnification
	bool  aiming;       // the soldier looks along his weapon while the button is held
	float zoomed = 1;   // the magnification of a soldier's view on its way to the new one
	float head[3];      // his eyes without the shake of his steps: from his position, but the height is that of the world
	char  rider[64];    // the soldier who got into the vehicle with the player, or gets out of it now
	char  boarding[64]; // the vehicle he walks to
	bool  getting_out;
	void* looked_at; // the unit at the aim point

	void capture( int on )
	{
		for ( float key : { set.forward, set.back, set.left, set.right, set.brake, set.fire, set.fire_secondary, set.sight, set.commander, set.magnify, set.shell, set.run, set.prone, set.seat, set.weapon, set.grenade, set.mount, set.help } )
		{
			int vk = ( int )key;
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
		gt->mouse_hold( 0 );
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
		float  eye[3]   = { position[0], position[1] + set.height, position[2] };
		gt->camera_set( eye, yaw, pitch );
		fov     = gt->camera_fov( 0 );
		view    = vehicle || set.first_person == 0 ? VIEW_BEHIND : VIEW_SIGHT;
		aiming  = false;
		zoomed  = 1;
		head[1] = 0;
		strong  = false;
		shell   = 0;
		for ( int i = 0; i < 3; ++i )
		{
			// the gun stays where it points until the first frame sets a target
			lay[i] = vehicle ? state.muzzle[i] + state.gun_forward[i] * 1000 : man.position[i];
		}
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

	// The key is down, or it was for less than a frame.
	bool held( float key )
	{
		bool tapped = gt->key_pressed( ( int )key );
		return gt->key_down( ( int )key ) || tapped;
	}

	// How far the view is zoomed in now.
	float magnification()
	{
		if ( soldier )
		{
			return zoomed;
		}
		float weak = view == VIEW_COMMANDER ? 1 : set.zoom;
		return view == VIEW_BEHIND ? 1 : !strong        ? weak
		                       : view == VIEW_COMMANDER ? set.zoom
		                                                : std::max( set.zoom, set.zoom_strong );
	}

	// The place of a commander who can look out, or -1.
	int commander()
	{
		gtm_place crew;
		for ( int i = 0; !gt->vehicle_place( vehicle, i, &crew ); ++i )
		{
			if ( !strcmp( crew.name, "wp_commander" ) && crew.manned )
			{
				return i;
			}
		}
		return -1;
	}

	// The eye of the player in the vehicle for the sight or the hatch of the commander. False when there is none.
	bool eye_in_vehicle( float eye[3] )
	{
		gtm_sight sight;
		int       from = view == VIEW_COMMANDER ? commander() : place;
		if ( view == VIEW_BEHIND || gt->vehicle_kind( vehicle ) >= GTM_PLANE || gt->vehicle_sight( vehicle, from, &sight ) )
		{
			return false;
		}
		memcpy( eye, view == VIEW_COMMANDER ? sight.hatch : sight.eye, 3 * sizeof *eye );
		eye[1] += view == VIEW_COMMANDER ? 0.25f : 0; // his eyes are above the edge of the hatch
		return true;
	}

	// A movement of the mouse back to the gun. What the gun has not turned yet goes ten times as fast, or the player would
	// wait for the view to come back.
	float turned( float lead, float by )
	{
		return lead * by < 0 ? by + std::copysign( std::min( 9 * fabsf( by ), fabsf( lead ) ), by ) : by;
	}

	// A sight turns with its gun: the view stays near the point where the gun shoots and follows it as fast as it turns.
	void hold_to_gun( const float eye[3], const gtm_vehicle_state& state, float angle, float dt, float* view_yaw, float* view_pitch )
	{
		float range = 0, point[3];
		for ( int i = 0; i < 3; ++i )
		{
			range += ( target[i] - state.muzzle[i] ) * ( target[i] - state.muzzle[i] );
		}
		if ( gt->shell_path( vehicle, sqrtf( range ), point ) < 0 || state.gun_forward[1] > 0.4f )
		{
			gun_known = false;
			return; // a howitzer looks at the target, not along its barrel
		}
		float to[3] = { point[0] - eye[0], point[1] - eye[1], point[2] - eye[2] };
		// the gun turns in steps of the simulation, and the drop of the shell jumps with the range from a wall to the hills behind it
		float ease = gun_known ? 1 - expf( -dt / 0.06f ) : 1;
		gun_yaw += remainderf( atan2f( to[0], to[2] ) - gun_yaw, 6.2831853f ) * ease;
		gun_pitch += ( atan2f( to[1], hypotf( to[0], to[2] ) ) - gun_pitch ) * ease;
		gun_known   = true;
		float limit = angle * 0.35f, ahead = remainderf( yaw - gun_yaw, 6.2831853f );
		*view_yaw   = gun_yaw + std::clamp( ahead, -limit, limit );
		*view_pitch = gun_pitch + std::clamp( pitch - gun_pitch, -limit, limit );
		lead_yaw    = ahead - std::clamp( ahead, -limit, limit );
		lead_pitch  = pitch - *view_pitch;
	}

	// Moves the eye along the line of sight to the muzzle: the barrel is out of the picture, and the aim stays the same.
	void clear_barrel( const gtm_vehicle_state& state, float view_yaw, float view_pitch, float eye[3] )
	{
		gtm_sight sight;
		if ( gt->vehicle_sight( vehicle, place, &sight ) || !sight.optical )
		{
			return; // over open sights he sees his gun
		}
		float ahead[3] = { sinf( view_yaw ) * cosf( view_pitch ), sinf( view_pitch ), cosf( view_yaw ) * cosf( view_pitch ) }, way = 0;
		for ( int i = 0; i < 3; ++i )
		{
			way += ( state.muzzle[i] - eye[i] ) * ahead[i];
		}
		for ( int i = 0; i < 3; ++i )
		{
			eye[i] += ahead[i] * std::clamp( way, 0.0f, 8.0f );
		}
	}

	// The gun points so well at lay that the shell goes there.
	bool laid( const gtm_vehicle_state& state )
	{
		float range = 0, point[3], off = 0;
		for ( int i = 0; i < 3; ++i )
		{
			range += ( lay[i] - state.muzzle[i] ) * ( lay[i] - state.muzzle[i] );
		}
		range = sqrtf( range );
		if ( gt->shell_path( vehicle, range, point ) < 0 || state.gun_forward[1] > 0.4f )
		{
			return true; // a high arc: the crew knows
		}
		for ( int i = 0; i < 3; ++i )
		{
			off += ( lay[i] - point[i] ) * ( lay[i] - point[i] );
		}
		return sqrtf( off ) < 0.3f + range * 0.002f;
	}

	// Runs once a frame, before the game moves its camera.
	void frame( void*, void* message, void* )
	{
		const float dt = *( float* )( ( char* )message + 2 * sizeof( void* ) ); // the seconds this frame takes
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
				gt->key_pressed( set.toggle );
				looked_at            = nullptr;
				covered              = now;
				gtm_vehicle_input in = {};
				gtm_soldier_input go = {};
				go.prone             = prone;
				vehicle ? gt->vehicle_input( &in ) : gt->soldier_input( &go );
				gt->camera_fov( now ? fov : fov / magnification() );
				int dx, dy;
				gt->mouse_delta( &dx, &dy );
			}
			if ( covered )
			{
				gt->mouse_hold( 0 );
				return;
			}
		}
		if ( !vehicle && !soldier )
		{
			// the game's own use of the key, indirect fire, must not start with the same press
			// but it does where the host of a multiplayer battle allows no control
			void* unit = gt->in_battle() && !( gt->session( -1 ) & GTM_NO_CONTROL ) ? gt->selected() : nullptr;
			gt->capture_key( set.toggle, unit && gt->unit_is_players( unit ) );
		}
		if ( gt->key_pressed( set.toggle ) )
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

		if ( gt->key_pressed( set.mount ) )
		{
			mount( looked_at );
			if ( !vehicle || gt->vehicle_state( vehicle, &state ) )
			{
				return;
			}
		}
		if ( vehicle && gt->key_pressed( set.seat ) && next_weapon( false ) )
		{
			shell = 0;
		}
		if ( vehicle && gt->key_pressed( set.weapon ) && next_weapon( true ) )
		{
			shell = 0;
		}
		if ( gt->key_pressed( set.grenade ) )
		{
			vehicle ? launch() : ( void )gt->soldier_throw( target );
		}
		if ( gt->key_pressed( set.sight ) )
		{
			view = view == VIEW_SIGHT ? VIEW_BEHIND : VIEW_SIGHT;
		}
		if ( vehicle && gt->key_pressed( set.commander ) )
		{
			view = view == VIEW_COMMANDER || commander() < 0 ? VIEW_BEHIND : VIEW_COMMANDER;
		}
		if ( view == VIEW_COMMANDER && commander() < 0 )
		{
			view = VIEW_BEHIND; // he is hit
		}
		strong ^= gt->key_pressed( set.magnify ) != 0;
		help ^= gt->key_pressed( set.help ) != 0;
		if ( gt->key_pressed( set.prone ) )
		{
			prone = !prone;
		}
		if ( vehicle && gt->key_pressed( set.shell ) )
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

		if ( soldier )
		{
			float want = !aiming ? 1 : strong ? std::max( set.zoom, set.zoom_soldier )
			                                  : set.zoom_soldier;
			aiming     = gt->key_down( ( int )set.fire_secondary );
			zoomed += ( want - zoomed ) * ( 1 - expf( -dt / 0.05f ) );
		}
		float angle = fov / magnification();
		gt->camera_fov( angle );
		int dx, dy;
		gt->mouse_delta( &dx, &dy );
		yaw += turned( lead_yaw, ( float )dx * set.sensitivity * angle / fov );
		pitch += turned( lead_pitch, ( float )-dy * set.sensitivity * angle / fov );
		// up to where guns against aircraft and mortars point
		pitch = std::clamp( pitch, -1.2f, 1.3f );

		// the camera looks along the aim line: from behind a point above the turret or the soldier's head,
		// or from that point in the sight view
		float  view_yaw = yaw, view_pitch = pitch, inside[3];
		bool   in_vehicle = vehicle && eye_in_vehicle( inside );
		float* position   = vehicle ? state.position : man.position;
		bool   flies      = vehicle && gt->vehicle_kind( vehicle ) >= GTM_PLANE;
		float  height     = vehicle ? set.height : man.prone ? 0.5f
		                                                     : set.soldier_height;
		float  look[3]    = { sinf( yaw ) * cosf( pitch ), sinf( pitch ), cosf( yaw ) * cosf( pitch ) };
		float  pivot[3]   = { position[0], position[1] + height, position[2] };
		if ( in_vehicle )
		{
			memcpy( pivot, inside, sizeof pivot );
		}
		if ( soldier && !gt->soldier_eye( soldier, inside ) )
		{
			// a bit in front of his face, or the camera shows the inside of his head
			float ease = head[1] == 0 ? 1 : 1 - expf( -dt / 0.1f ), front[3] = { sinf( yaw ) * 0.16f, 0.06f, cosf( yaw ) * 0.16f };
			for ( int i = 0; i < 3; ++i )
			{
				float from = i == 1 ? 0 : position[i];
				head[i] += ( inside[i] - from - head[i] ) * ease;
				pivot[i] = view == VIEW_SIGHT || aiming ? from + head[i] + front[i] : pivot[i];
			}
		}
		float back = view != VIEW_BEHIND || aiming ? 0 : vehicle ? set.distance * ( flies ? 2.5f : 1.0f )
		                                                         : set.soldier_distance;
		// stay in front of the ground, a wall or a unit behind the camera
		float behind[3] = { -look[0], -look[1], -look[2] }, wall[3];
		if ( back > 0 )
		{
			gt->ray_hit( pivot, behind, vehicle ? vehicle : soldier, wall );
			back = std::min( back, std::max( hypotf( hypotf( wall[0] - pivot[0], wall[1] - pivot[1] ), wall[2] - pivot[2] ) - 0.5f, 0.5f ) );
		}
		float eye[3] = { pivot[0] - look[0] * back, pivot[1] - look[1] * back, pivot[2] - look[2] * back };
		looked_at    = gt->ray_hit( pivot, look, vehicle ? vehicle : soldier, target );
		lead_yaw = lead_pitch = 0;
		if ( in_vehicle && view == VIEW_SIGHT )
		{
			hold_to_gun( eye, state, angle, dt, &view_yaw, &view_pitch );
			clear_barrel( state, view_yaw, view_pitch, eye );
		}
		else
		{
			gun_known = false;
		}
		gt->camera_set( eye, view_yaw, view_pitch );
		gt->mouse_hold( 1 );

		float ahead = ( float )( gt->key_down( set.forward ) - gt->key_down( set.back ) );
		float side  = ( float )( gt->key_down( set.right ) - gt->key_down( set.left ) );
		if ( soldier )
		{
			// he goes where the camera looks
			gtm_soldier_input in = {};
			in.move[0]           = sinf( yaw ) * ahead + cosf( yaw ) * side;
			in.move[2]           = cosf( yaw ) * ahead - sinf( yaw ) * side;
			in.run               = gt->key_down( set.run );
			in.prone             = prone;
			in.aim               = 1;
			in.fire              = held( set.fire );
			memcpy( in.target, target, sizeof target );
			gt->soldier_input( &in );
			return;
		}
		gtm_vehicle_input in = {};
		in.throttle          = ahead;
		in.steer             = side;
		in.brake             = ( float )gt->key_down( set.brake );
		if ( flies )
		{
			in.brake -= ( float )gt->key_down( set.run ); // a helicopter climbs and goes down
		}
		in.aim            = 1;
		in.fire           = held( set.fire );
		in.fire_secondary = held( set.fire_secondary );
		in.shell          = shell;
		if ( view != VIEW_COMMANDER || in.fire || in.fire_secondary )
		{
			memcpy( lay, target, sizeof lay );
		}
		if ( view == VIEW_COMMANDER )
		{
			// he calls the target: the gunner turns the gun there first, then fires
			in.fire           = in.fire && laid( state );
			in.fire_secondary = in.fire_secondary && laid( state );
		}
		memcpy( in.target, lay, sizeof lay );
		if ( view == VIEW_SIGHT && set.ranging != 0 && !flies )
		{
			// the player holds over by the marks: the bore points where he looks
			in.aim = 2;
			for ( int i = 0; i < 3; ++i )
			{
				in.target[i] = pivot[i] + look[i] * 3000;
			}
		}
		gt->vehicle_input( &in );
	}

	// direct-control take [UNIT] | release | look YAW PITCH | view [N] | state [UNIT]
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
		else if ( !strcmp( verb, "aim" ) )
		{
			// how far the shell misses the point the player looks at, for tests
			float             hit[3] = {}, spread = 0;
			void*             unit = nullptr;
			gtm_vehicle_state s;
			if ( gt->vehicle_state( vehicle, &s ) )
			{
				snprintf( reply, size, "error: no vehicle" );
				return;
			}
			int struck = gt->shell_hit( vehicle, hit, &unit, &spread );
			snprintf( reply, size, "view %d target %.2f %.2f %.2f lay %.2f %.2f %.2f hit %d %.2f %.2f %.2f unit %s spread %.2f miss %.2f laid %d", view, target[0], target[1], target[2], lay[0], lay[1], lay[2], struck, hit[0], hit[1], hit[2], unit ? gt->unit_name( unit ) : "-", spread, hypotf( hypotf( hit[0] - lay[0], hit[1] - lay[1] ), hit[2] - lay[2] ), laid( s ) );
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

	const char* const ranging[] = { "by the gunner", "by the range marks", nullptr };

#define KEY( name, label ) { GTM_KEY, "keys", #name, label, &set.name, 0, 0, 0, nullptr }
#define NUMBER( section, name, label, low, high, step ) { GTM_NUMBER, section, #name, label, &set.name, low, high, step, nullptr }
	gtm_option page[] = {
		{ GTM_HEADING, nullptr, nullptr, "Vehicle and soldier", nullptr, 0, 0, 0, nullptr },
		KEY( toggle, "Take or release the selected unit" ),
		KEY( forward, "Forward" ),
		KEY( back, "Back" ),
		KEY( left, "Left" ),
		KEY( right, "Right" ),
		KEY( brake, "Brake; a helicopter climbs" ),
		KEY( run, "Run; a helicopter goes down" ),
		KEY( prone, "Lie down or stand up" ),
		KEY( mount, "Get in or out" ),
		{ GTM_HEADING, nullptr, nullptr, "Weapons", nullptr, 0, 0, 0, nullptr },
		KEY( fire, "Fire" ),
		KEY( fire_secondary, "Fire the other weapon on the mount; a soldier aims" ),
		KEY( shell, "Next type of shell" ),
		KEY( grenade, "Smoke launcher, bomb or grenade" ),
		KEY( seat, "Next place of the crew" ),
		KEY( weapon, "Next weapon of the place" ),
		{ GTM_CHOICE, "sight", "ranging", "The range in the sight view is set", &set.ranging, 0, 0, 0, ranging },
		{ GTM_HEADING, nullptr, nullptr, "Views", nullptr, 0, 0, 0, nullptr },
		KEY( sight, "Sight view; first person of a soldier" ),
		KEY( commander, "Commander's view" ),
		KEY( magnify, "Stronger magnification" ),
		KEY( help, "Show the controls" ),
		NUMBER( "camera", zoom, "Magnification", 1, 12, 0.5f ),
		NUMBER( "camera", zoom_strong, "Stronger magnification", 1, 24, 0.5f ),
		NUMBER( "camera", zoom_soldier, "Magnification when a soldier aims", 1, 6, 0.5f ),
		{ GTM_TOGGLE, "camera", "first_person", "Soldiers start in first person", &set.first_person, 0, 0, 0, nullptr },
		NUMBER( "camera", sensitivity, "Mouse sensitivity", 0.0002f, 0.02f, 0.0002f ),
		NUMBER( "camera", distance, "Metres behind a vehicle", 3, 40, 0.5f ),
		NUMBER( "camera", height, "Metres above a vehicle", 1, 15, 0.2f ),
		NUMBER( "camera", soldier_distance, "Metres behind a soldier", 1, 15, 0.5f ),
		NUMBER( "camera", soldier_height, "Eye height of a soldier", 0.5f, 4, 0.1f ),
		{ GTM_HEADING, nullptr, nullptr, "Display", nullptr, 0, 0, 0, nullptr },
		{ GTM_TOGGLE, "display", "panel", "Status panel", &set.panel, 0, 0, 0, nullptr },
		NUMBER( "display", panel_size, "Size of the panel", 0.6f, 2, 0.1f ),
		{ GTM_TOGGLE, "display", "impact", "Mark where the shell will hit", &set.impact, 0, 0, 0, nullptr },
	};
#undef KEY
#undef NUMBER

	void render( void*, void*, void* )
	{
		if ( ( vehicle || soldier ) && !covered && gt->vehicle_taken() == vehicle && gt->soldier_taken() == soldier )
		{
			draw();
		}
	}

	// The player changed a key: the old one goes back to the game.
	void changed( int, void* )
	{
		for ( int vk = 1; vk < 256; ++vk )
		{
			gt->capture_key( vk, 0 );
		}
		capture( ( vehicle || soldier ) && !covered );
	}
} // namespace

// "wp_mgunner" in words
const char* dc::place_name( const char* name )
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

int gtm_mod_init( const gtm_api* api )
{
	if ( api->version < 5 )
	{
		api->log( "direct-control: this version needs the modkit 1.5.0 or later" );
		return 1;
	}
	gt = api;
	gt->on_message( "i_gamecam", "gamecam", "tick", GTM_BEFORE, frame, nullptr );
	gt->on_message( "i_cursor", "cursor", "render", GTM_AFTER, render, nullptr );
	gt->menu( "Direct Control", page, ( int )std::size( page ), changed, nullptr );
	gt->add_command( "direct-control", "take [UNIT] | release | look YAW PITCH | aim | state [UNIT]: take over a vehicle, a gun or a soldier of the player's side", command, nullptr );
	return 0;
}
