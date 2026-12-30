// MTE MK1 v3.2
// Copyleft 2011, 2026 by The Mojon Twins

// config.h - Punchy (the MK1_NES tester 02_tester_punchy), ZX and CPC mode 0

#define MIN_FAPS_PER_FRAME 			3		// 50 / N fps if possible (Punchy: 16.7 fps; 2 works too, see below)
//#define MODE_128K_DUAL 					// ZX: on a 128K, WYZ music & AY effects from RAM1 (see speccy.h)
//#define SFX_IDLE_PLAYER 					// ZX: non blocking beeper effects in the idle frame time (sfx_player.h)
//#define SFX_MIN_SLICE 			1500 	// ZX: with SFX_IDLE_PLAYER, minimum sound per frame (~21 T-states units)
//#define WYZ_FX_CHANNEL 			0 		// CPC: effects over channel A (drums on B), as the original
//#define WYZ_SONG_BUFFER 			0x8DB0 	// CPC: biggest song unpacked (title, 579 bytes) ends at 0x9000
//#define WYZ_CUSTOM_NOTES 					// CPC: the game's note table, in wyz/notas.h
//#define WYZ_CUSTOM_EFFECTS_TABLE 			// CPC: TABLA_EFECTOS is in wyz/efectos.h (more than 10 effects)
#define BLACK_PEN		 			0		// For CPC, which pen is black? (CPC_DIRTY mode 0: 0)
//#define AUTO_SPLIT 						// For CPC, but hud must be 32 raster on top and MODE 1
//#define ALWAYS_SPLIT 						// Useful for DIRECT_TO_PLAY
//#define CUSTOM_SCREENS 					// title_screen (), game_over (), game_ending () (and the screens) are yours: custom_screens.h
//#define NO_TITLE_VERSION 				// Don't print "MK1 V3.2" over the title art
#define CPC_SCREENS_SUFFIX 				// (CPC) screens are titlec_cpc.bin, marcoc_cpc.bin, endingc_cpc.bin (ZX + CPC games)
//#define NO_PAL_MAP 						// For CPC, with AUTO_SPLIT, only one pal (my_inks)

// TURN THIS OFF FOR RELEASE!!!!
//#define DEBUG_NAVIGATOR 					// s + directions (ZX) or x + directions (CPC) to nav map

//#define PACKED_ENEMS 						// Store x1, y1, x2, y2 as two XY bytes.
//#define FIXED_ENEMS_LIMITS  				// If x1, y1, x2, y2 NEVER change.
//#define INDEXED_ENEMS 					// Don't include empty enems & use index

// ============================================================================
// I. General configuration
// ============================================================================

// In this section we define map dimmensions, initial and authomatic ending conditions, etc.

#define MAP_W						4		//
#define MAP_H						1		// Map dimmensions in screens
#ifdef PN_TEST_SCR 							// (testing: PNFLAGS="-DPN_TEST_SCR=1 -DPN_TEST_X=4")
	#define SCR_INICIO				PN_TEST_SCR
	#define PLAYER_INI_X			PN_TEST_X
	#ifndef PN_TEST_Y
		#define PN_TEST_Y 8
	#endif
	#define PLAYER_INI_Y			PN_TEST_Y
#else
	#define SCR_INICIO				0		// Initial screen
	#define PLAYER_INI_X			2		//
	#define PLAYER_INI_Y			1		// Initial tile coordinates
#endif
//#define SCR_FIN 					99		// Last screen. 99 = deactivated.
//#define PLAYER_FIN_X				99		//
//#define PLAYER_FIN_Y				99		// Player tile coordinates to finish game
//#define PLAYER_NUM_OBJETOS			26		// Objects to get to finish game
#define WIN_ON_KILLS				6		// Punchy: the 6 enemies of the tester (ANDed with the above if defined)
#define PLAYER_LIFE 				5		// Max and starting life gauge.
#define PLAYER_REFILL				1		// Life recharge

// ============================================================================
// II. Engine type
// ============================================================================

// This section is used to define the game engine behaviour. Many directives are related,
// and others are mutually exclusive. I think this will be pretty obvious when you look at them. 

// Right now the shooting engine is only compatible with the side-view engine.

// General directives:
// -------------------

//#define PLAYER_PUSH_BOXES 				// If defined, tile #14 is pushable
//#define DIRECT_TO_PLAY					// If defined, title screen is also the game frame.
#define DEACTIVATE_KEYS						// If defined, keys are not present.
//#define FIRE_TO_USE_KEY 					// If defined, press fire to use key.
#define DEACTIVATE_OBJECTS					// If defined, objects are not present.
//#define ONLY_ONE_OBJECT					// If defined, only one object can be carried at a time.
//#define OBJECT_COUNT				1		// Defines which FLAG will be used to store the object count.
//#define DEACTIVATE_REFILLS				// If defined, no random refills.
//#define DEACTIVATE_EVIL_TILE				// If defined, no killing tiles (behaviour 1) are detected.
//#define PLAYER_BOUNCES					// If defined, collisions make player bounce
#define PLAYER_FLICKERS 				 	// If defined, collisions make player flicker instead.
//#define ENABLE_BOTIBOINS					// If defined, enable botiboins on beh 2.

// Shooting behaviour (only side view!)
// ------------------------------------
//#define PLAYER_CAN_FIRE 					// If defined, shooting engine is enabled.
//#define PLAYER_BULLET_SPEED 		8		// Pixels/frame. 
//#define MAX_BULLETS 				3		// Max number of bullets on screen. Be careful!.
//#define PLAYER_BULLET_Y_OFFSET	4		// vertical offset from the player's top.
//#define ENEMS_LIFE_GAUGE			5		// Amount of shots needed to kill enemies.
//#define PLAYER_AX_RECOIL 			128		// Push player back a bit when firing

// Random Respawn Fanties
// ----------------------
//#define RANDOM_RESPAWN					// If defined, automatic flying enemies spawn on killed enemies
//#define FANTY_MAX_V 				256 	// Flying enemies max speed.
//#define FANTY_A 					12		// Flying enemies acceleration.
//#define FANTIES_LIFE_GAUGE		10		// Amount of shots needed to kill flying enemies.
//#define ENEMIES_MAY_DIE

// Make your own!
// --------------
#define ENABLE_CUSTOM_ENEMS					// Punchies, shooties, warpers (pn_enems.h)
#define ENEMS_LIFE_GAUGE			3		// Punches / kicks to kill an enemy
#define FORCE_ENEMS_LIFE 					// (life gauge without PLAYER_CAN_FIRE)

// Scripting
// ---------

//#define ACTIVATE_SCRIPTING				// Activates msc scripting and flag related stuff.
//#define SCRIPTING_DOWN					// Use DOWN as the action key.
//#define SCRIPTING_KEY_M					// Use M as the action key instead.
											// If none are selected, FIRE is used.
//#define NO_INDEXED_SCRIPTING 				// You aren't using * SCREEN * sections.
//#define ENABLE_ENCODED_TEXT 				// Add support for TEXT BOX
//#define ENABLE_DIALOG						// Add support for DIALOG

// Top view:
// ---------

//#define PLAYER_MOGGY_STYLE				// Enable top view.
//#define FAKE_SIDE_VIEW 					// For gravity 0 games! Needs PLAYER_MOGGY_STYLE enabled.

// Side view:
// ----------

//#define PLAYER_HAS_JUMP 					// If defined, player is able to jump. (Punchy: pn_player.h)
//#define PLAYER_JUMP_FIRE_ONLY				// Won't jump with UP, only FIRE
//#define JUMP_ON_UP_ONLY 					// Jump with UP only (as with PLAYER_CAN_FIRE), leaving FIRE for custom.h
//#define PLAYER_JUMP_FRAMES 		8		// Frames of thrust while the jump key is held (default 8)
//#define PLAYER_HAS_JETPAC 				// If defined, player can thrust a vertical jetpac
//#define PLAYER_KILLS_ENEMIES		  		// If defined, stepping on enemies kills them
//#define PLAYER_MIN_KILLABLE 		3		// Only kill enemies with id >= PLAYER_MIN_KILLABLE
#define ENEMIES_CAN_DIE						// enems_kill () + KILLED counter without PLAYER_KILLS_ENEMIES (kill from custom.h)
#define SIMPLE_PLATFORMS 					// No type 4 tiles or no type 8s over type 4s.
//#define AVOID_PLATFORM_HOP 				// Only works if SIMPLE_PLATFORMS is DISABLED!
//#define JUMP_DOWN_PLATFORM 				// Use down on type 4s to jump down.
//#define DEACTIVATE_MOVING_PLATFORMS 		// No moving platforms, type 4s are normal linear.

// Custom:
// -------

#define PLAYER_CUSTOM_VENG 					// Punchy: NES jump, ladders, propellers (pn_player.h)
//#define PLAYER_CUSTOM_HENG 				// Replace Horizontal axis for your own
//#define PLAYER_CUSTOM_FRAME 				// Replace frame number selection for your own
#define PLAYER_CUSTOM_FRAME_PTR 			// player_custom_frame_ptr () sets player.next_frame
//#define PLAYER_CUSTOM_MOVE 				// Replace physics + collision (addons/ramiro.h)
#define PLAYER_CUSTOM_BG_HIT 				// Killing tiles: respawn on the last safe place
//#define PLAYER_MOVE_OVERRIDE 				// Call to player_move_override before move
//#define ENABLE_CUSTOM_MAP_RENDERER 		// Implement your own map renderer / map data.
//#define ENABLE_CUSTOM_HOTSPOTS 			// Add your own hotspots!
//#define ENABLE_CUSTOM_FLICK 				// define flick_* in custom_flicks.h, return 0 to override flick
#define ENABLE_CUSTOM_SPRITES 				// Punchy: 3 pieces (8x16), 4 cocos (8x8)
#define NUMBLOCKS 					110		// (ZX) splib2 blocks: 4 x 16 (16x32) + 3 x 7 (8x16) + 4 x 5 (8x8)
#define MAX_CUSTOM_SW_SPRITES		7		// (CPC) sprite slots for you, from SP_CUSTOM_BASE
#define ENABLE_CUSTOM_GAME_START 			// custom_game_start () when a game starts
#define ENABLE_CUSTOM_SCREEN_ENTER 			// custom_screen_enter () after a screen is set up
#define ENABLE_CUSTOM_PRE_MOVE 				// custom_pre_move () every frame: keys read, enemies done, player not moved yet
#define ENABLE_CUSTOM_FLICK 				// custom_flick.h: the map is 4 x 1
//#define ENABLE_CUSTOM_CODE 				// Enables entering_screen () & before_vsync ()

// Big sprites (Punchy)
#define BIG_SPRITES 						// 16x32 player and enemies, drawn 16 px over their 16x16 box
#define BIG_SPR_FRAME0 		spr_tall 		// (ZX) the frame they are created with
#define PLAYER_SPR_DX 		_pn_pdx 		// (ZX) x of the player's sprite, relative to gpx
#define PLAYER_VSTRETCH_BG 			8		// The player's box goes 8 px up against tiles...
#define PLAYER_VSTRETCH_FG 			8		// ... and against enemies
#define ENEMS_VSTRETCH_FG 			8		// Enemies' boxes go 8 px up against the player
#define CD_GEOMETRY 						// (CPC_DIRTY) sizes per slot: cd_geom [] (pn_gfx.h)
#define CD_CACHE_END 				0xB500	// (CPC_DIRTY) sprite caches B000-B4FF
//#define ENABLE_CUSTOM_LEVELS 			// custom_level_setup () before each game/level, custom_level_won () to go on

#define CUSTOM_SPRITE_CELLS 				// Use your own sprite cell luts from custom_sprite_cells.h
//#define CPC_CUSTOM_KEYS 					// (CPC) def_keys / def_keys_joy in cpc_keys.h instead of cpc.h's
//#define ENEMS_CELL_OFFSET 		8 		// If the above is defined, this is the 1st cell for the enemies.

// ============================================================================
// III. Screen configuration
// ============================================================================

// This sections defines how stuff is rendered, where to show counters, etcetera
// It's good practice to comment what you are not using!

#define VIEWPORT_X					1		//
#define VIEWPORT_Y					2		// Viewport character coordinates
#define LIFE_X						6		//
#define LIFE_Y						0		// Life gauge counter character coordinates
//#define OBJECTS_X					11		//
//#define OBJECTS_Y					0		// Objects counter character coordinates
//#define OBJECTS_ICON_X			9		// 
//#define OBJECTS_ICON_Y			21		// Objects icon character coordinates (use with ONLY_ONE_OBJECT)
//#define KEYS_X						17		//
//#define KEYS_Y						0		// Keys counter character coordinates
#define KILLED_X					19		//
#define KILLED_Y					0		// Kills counter character coordinates
//#define ITEM_X 					7		// 
//#define ITEM_Y 					0 		//
//#define ITEM_FLAG 				0 		// Show item @ flag
//#define TEXT_X 					4		//
//#define TEXT_Y					3		// To use TEXT from the script
//#define TEXT_A 					71      // (Speccy only) text atribute.
//#define CPC_TEXT_NEWLINE 				// (CPC) draw_text: '%' is a new line, as on the ZX (else it's char 37)
//#define CPC_CORTINA 					// (CPC, MODE_0) cortina () slides the screen out to black, as on the ZX (else nothing)
//#define CPC_BEHIND_TILES 				// (CPC, links cpcrslib_fg_mt) The tiles drawn over the sprites: behindtilemasks.h
//#define TITLE_VERSION_Y 			12 		// Row of the version text in the title screen (12 if undefined)
//#define MODE_0_NIBBLE 				// (CPC_DIRTY, MODE_0) 16 pens for tiles and sprites, masked sprites
//#define TRANSPARENT_PEN 			0	// (MODE_0_NIBBLE) the sprites' transparent pen
//#define CPC_SCREEN_80 				// (CPC_DIRTY) standard 80 x 200 screen (screens: mkts_om mode=scr)

// Graphic FX, uncomment which applies...

// (CPC) build with -DCPC_DIRTY for the renderer without superbuffer (cpc_dirty.h)
#define CHR_MAPPED_TILES 					// tile t = 4 chars from tile_map [t*8..] (mkts_om tile maps: attr, char x 4; CPC_DIRTY: 4 patterns)
//#define TILE_ATTR_MASK 				// (ZX, CHR_MAPPED_TILES) tiles drawn with (attr & tile_attr_and) | tile_attr_or
//#define VARIABLE_MAP_W 				// map width per level in map_w; MAP_W x MAP_H only sizes the arrays
#define DIGIT_BASE 					16		// character of '0' for the HUD numbers (ASCII - 32 font)
//#define GAME_OVER_TEXT 			my_text	// char array (codes + 32, 0-ended) for game over; default "GAME OVER!"
//#define USE_AUTO_SHADOWS				// Automatic shadows made of darker attributes
//#define USE_AUTO_TILE_SHADOWS			// Automatic shadows using specially defined tiles 32-47.
//#define UNPACKED_MAP					// Full, uncompressed maps. Shadows settings are ignored.
//#define RLE_MAP 					53 	// Use RLE compression (values 44, 54, 62; see docs)
//#define MAPPED_TILESETS 				// RLE_MAP: tile = tileset_mappings [tile] (pointer to 16 bytes you set)
//#define CUSTOM_RENDERER 				// RLE_MAP: custom_renderer () may change each tile before it is drawn
//#define CUSTOM_CLEAR_TILE 			// custom_clear_tile () sets _t, _n: what an opened lock leaves (default tile 0)
//#define NO_MASKS		sp_OR_SPRITE 	// Sprites are rendered using OR instead of masks.
//#define PLAYER_TALL 					// (ZX, NO_MASKS) 16x24 player (speccy/player.h, sprcnv2 tall), 8 px above its box
//#define PLAYER_ALTERNATE_ANIMATION	// If defined, animation is 1,2,3,1,2,3... 
#define NO_ALT_BG 						// No subs 0 for 19 at random
//#define HOTSPOTS_FIRST_TILE		32 	// Override default value of 16
//#define REVERSE_OBJECT_COUNT 			// Count objects left rather than objects got
//#define ENABLE_ANIMATED_TILES 	46  // Must be EVEN
//#define TILANIM_PERIOD 			16  // Must be power of two

// ============================================================================
// IV. Player movement configuration
// ============================================================================

// This section is used to define which constants are used in the gravity/acceleration engine.
// If a side-view engine is configured, we have to define vertical and horizontal constants
// separately. If a top-view engine is configured instead, the horizontal values are also
// applied to the vertical component, vertical values are ignored.

// IV.1. Vertical movement. Only for side-view.

// Punchy: the vertical engine is pn_player.h (NES constants). Horizontal:
// the NES ones (60 Hz) x 3.6 (speed) and x 12.96 (acceleration) at 16.7 fps
// (MIN_FAPS_PER_FRAME 3), x 2.4 and x 5.76 at 25 fps (2).

#define PLAYER_MAX_VY_CAYENDO	922 	// Max falling speed (not used: pn_player.h)
#define PLAYER_G				207		// Gravity acceleration (not used: pn_player.h)

#define PLAYER_VY_INICIAL_SALTO 192		// Initial junp velocity (64/64 = 1 píxel/frame)
#define PLAYER_MAX_VY_SALTANDO	312 	// Max jump velocity (320/64 = 5 píxels/frame)
#define PLAYER_INCR_SALTO		32		// acceleration while JUMP is pressed (48/64 = 0.75 píxeles/frame^2)

#define PLAYER_INCR_JETPAC		32		// Vertical jetpac gauge
#define PLAYER_MAX_VY_JETPAC	256 	// Max vertical jetpac speed

// IV.2. Horizontal (side view) or general (top view) movement.

#if MIN_FAPS_PER_FRAME == 3
	#define PLAYER_MAX_VX		461 	// NES 128
	#define PLAYER_AX			207		// NES 16
	#define PLAYER_RX			207		// NES 16
#else
	#define PLAYER_MAX_VX		307
	#define PLAYER_AX			92
	#define PLAYER_RX			92
#endif

// ============================================================================
// V. Tile behaviour
// ============================================================================

// Defines the behaviour for each tile. Remember that if keys are activated, tile #15 is a bolt
// and, therefore, it should be made a full obstacle!

// 0 = Walkable (no action)
// 1 = Walkable and kills.
// 2 = Walkable and hides.
// 4 = Platform (only stops player if falling on it)
// 8 = Full obstacle (blocks player from all directions)
// Punchy: 16 = breakable (with 8: 24), 32 = ladder, 64 = float (set over
// propellers, pn_player.h)

// 128|N = Special tile (scripting)

unsigned char comportamiento_tiles [] = {
	0, 8, 8, 8, 8, 8, 1, 8,32, 4, 4, 4, 8, 0, 0,24,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

// On CPC, using MODE_1 and AUTO_SPLIT, add here your custom palete includes
// Then change cpc/palmap.h
#if defined CPC && defined MODE_1 && defined AUTO_SPLIT

	#include "cpc/pal0.h"
	#include "cpc/pal1.h"
	#include "cpc/pal2.h"
	#include "cpc/pal3.h"

#endif
