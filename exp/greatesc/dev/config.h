// MTE MK1 v3.2
// Copyleft 2011, 2026 by The Mojon Twins

// config.h - "Camp Escape", a top-down study of The Great Escape (1986)
// built on MK1 v3.2 for the ZX Spectrum 48K.

#define MIN_FAPS_PER_FRAME 			2		// 50 / N fps if possible
//#define MODE_128K_DUAL 					// ZX: on a 128K, WYZ music & AY effects from RAM1 (see speccy.h)
//#define SFX_IDLE_PLAYER 					// ZX: non blocking beeper effects in the idle frame time (sfx_player.h)
//#define SFX_MIN_SLICE 			1500 	// ZX: with SFX_IDLE_PLAYER, minimum sound per frame (~21 T-states units)
//#define WYZ_FX_CHANNEL 			0 		// CPC: effects over channel A (drums on B), as the original
//#define WYZ_SONG_BUFFER 			0x8DB0 	// CPC: biggest song unpacked (title, 579 bytes) ends at 0x9000
//#define WYZ_CUSTOM_NOTES 					// CPC: the game's note table, in wyz/notas.h
//#define WYZ_CUSTOM_EFFECTS_TABLE 			// CPC: TABLA_EFECTOS is in wyz/efectos.h (more than 10 effects)
#define BLACK_PEN		 			1		// For CPC, which pen is black?
//#define AUTO_SPLIT 						// For CPC, but hud must be 32 raster on top and MODE 1
//#define ALWAYS_SPLIT 						// Useful for DIRECT_TO_PLAY
//#define CUSTOM_SCREENS 					// title_screen (), game_over (), game_ending () (and the screens) are yours: custom_screens.h

// ============================================================================
// I. General configuration
// ============================================================================

#define MAP_W						6		//
#define MAP_H						5		// Map dimmensions in screens
#define SCR_INICIO					18		// Initial screen: Hut 1, your bunk
#define PLAYER_INI_X				3		//
#define PLAYER_INI_Y				3		// Initial tile coordinates
//#define SCR_FIN 					99		// Last screen. 99 = deactivated.
//#define PLAYER_FIN_X				99		//
//#define PLAYER_FIN_Y				99		// Player tile coordinates to finish game
#define PLAYER_NUM_OBJETOS			99		// Unused (scripting decides victory)
//#define WIN_ON_KILLS				20		// Win when player.killed reaches this (ANDed with the above if defined)
#define PLAYER_LIFE 				99		// Life = MORALE. Max value; the script sets 50 at start.
#define PLAYER_REFILL				0		// No refills.

// ============================================================================
// II. Engine type
// ============================================================================

//#define PLAYER_PUSH_BOXES 				// If defined, tile #14 is pushable
//#define DIRECT_TO_PLAY					// If defined, title screen is also the game frame.
#define DEACTIVATE_KEYS						// No engine keys/bolts: doors are scripted.
//#define FIRE_TO_USE_KEY 					// If defined, press fire to use key.
#define DEACTIVATE_OBJECTS					// No engine objects: items are scripted.
//#define ONLY_ONE_OBJECT					// If defined, only one object can be carried at a time.
#define OBJECT_COUNT				2		// Flag 2 (%CLOCK) is drawn at OBJECTS_X/Y: the camp clock.
//#define DEACTIVATE_REFILLS				// If defined, no random refills.
#define DEACTIVATE_EVIL_TILE				// No killing tiles.
//#define PLAYER_BOUNCES						// If defined, collisions make player bounce
#define PLAYER_FLICKERS 				 	// (Guards never "hit": see this_enemy_kills in custom.h)
//#define ENABLE_BOTIBOINS					// If defined, enable botiboins on beh 2.
//#define PLAYER_CAN_FIRE 					// If defined, shooting engine is enabled.
//#define PLAYER_BULLET_SPEED 		8		// Pixels/frame. 
//#define MAX_BULLETS 				3		// Max number of bullets on screen. Be careful!.
//#define PLAYER_BULLET_Y_OFFSET	4		// vertical offset from the player's top.
//#define ENEMS_LIFE_GAUGE			5		// Amount of shots needed to kill enemies.
//#define PLAYER_AX_RECOIL 			128		// Push player back a bit when firing
//#define RANDOM_RESPAWN					// If defined, automatic flying enemies spawn on killed enemies
//#define FANTY_MAX_V 				256 	// Flying enemies max speed.
//#define FANTY_A 					12		// Flying enemies acceleration.
//#define FANTIES_LIFE_GAUGE		10		// Amount of shots needed to kill flying enemies.

// Enemies can be put out of action (dogs that eat the food). Normally this is
// defined by the engine only for killing/shooting games.
#define ENEMIES_MAY_DIE

// Make your own!
// --------------
#define ENABLE_CUSTOM_ENEMS					// Guards never hurt: the script decides (custom.h)

// Scripting
// ---------

#define ACTIVATE_SCRIPTING					// Activates msc scripting and flag related stuff.
											// FIRE (SPACE) is the action key.
//#define SCRIPTING_DOWN					// Use DOWN as the action key.
//#define SCRIPTING_KEY_M					// Use M as the action key instead.
											// If none are selected, FIRE is used.
//#define NO_INDEXED_SCRIPTING 				// You aren't using * SCREEN * sections.
#define ENABLE_ENCODED_TEXT 				// TEXT BOX support (extern.h draws the boxes)
//#define ENABLE_DIALOG						// Add support for DIALOG

// Top view:
// ---------

#define PLAYER_MOGGY_STYLE					// Top view, 4 directions.
//#define FAKE_SIDE_VIEW 					// For gravity 0 games! Needs PLAYER_MOGGY_STYLE enabled.
//#define PLAYER_HAS_JUMP 					// If defined, player is able to jump.
//#define PLAYER_JUMP_FIRE_ONLY				// Won't jump with UP, only FIRE
//#define JUMP_ON_UP_ONLY 					// Jump with UP only (as with PLAYER_CAN_FIRE), leaving FIRE for custom.h
//#define PLAYER_JUMP_FRAMES 		8		// Frames of thrust while the jump key is held (default 8)
//#define PLAYER_VSTRETCH_BG 		8		// The player's box goes this much higher against tiles (tall players)
//#define PLAYER_VSTRETCH_FG 		8		// ... and against enemies
//#define ENEMS_VSTRETCH_FG 		8		// The enemies' boxes go this much higher against the player
//#define PLAYER_HAS_JETPAC 				// If defined, player can thrust a vertical jetpac
//#define PLAYER_KILLS_ENEMIES		  		// If defined, stepping on enemies kills them
//#define PLAYER_MIN_KILLABLE 		3		// Only kill enemies with id >= PLAYER_MIN_KILLABLE
//#define ENEMIES_CAN_DIE					// enems_kill () + KILLED counter without PLAYER_KILLS_ENEMIES (kill from custom.h)
//#define SIMPLE_PLATFORMS 					// No type 4 tiles or no type 8s over type 4s.
//#define AVOID_PLATFORM_HOP 				// Only works if SIMPLE_PLATFORMS is DISABLED!
//#define JUMP_DOWN_PLATFORM 				// Use down on type 4s to jump down.
//#define DEACTIVATE_MOVING_PLATFORMS 		// No moving platforms, type 4s are normal linear.
//#define PLAYER_CUSTOM_VENG 				// Replace Vertical axis for your own 
//#define PLAYER_CUSTOM_HENG 				// Replace Horizontal axis for your own

// Custom:
// -------

//#define PLAYER_CUSTOM_FRAME 				// Replace frame number selection for your own
//#define PLAYER_CUSTOM_FRAME_PTR 			// player_custom_frame_ptr () sets player.next_frame (any frame, a flip buffer...)
//#define PLAYER_CUSTOM_MOVE 				// Replace physics + collision (addons/ramiro.h)
//#define PLAYER_CUSTOM_BG_HIT 				// Implement your own bounce.
//#define PLAYER_MOVE_OVERRIDE 				// Call to player_move_override before move
//#define ENABLE_CUSTOM_MAP_RENDERER 		// Implement your own map renderer / map data.
//#define ENABLE_CUSTOM_HOTSPOTS 			// Add your own hotspots!
//#define ENABLE_CUSTOM_FLICK 				// define flick_* in custom_flicks.h, return 0 to override flick
#define ENABLE_CUSTOM_CODE 				// Enables entering_screen () & before_vsync ()
//#define ENABLE_CUSTOM_SPRITES 			// custom_sprites_create/render/hide () for your own sprites
//#define NUMBLOCKS 				40		// (ZX) splib2 blocks: raise 10 per 16x16 / 5 per 8x8 custom sprite
//#define MAX_CUSTOM_SW_SPRITES		0		// (CPC) sprite slots for you, from SP_CUSTOM_BASE
//#define ENABLE_CUSTOM_GAME_START 			// custom_game_start () when a game starts
//#define ENABLE_CUSTOM_SCREEN_ENTER 		// custom_screen_enter () after a screen is set up
//#define ENABLE_CUSTOM_PRE_MOVE 			// custom_pre_move () every frame: keys read, enemies done, player not moved yet
//#define ENABLE_CUSTOM_LEVELS 			// custom_level_setup () before each game/level, custom_level_won () to go on
//#define CUSTOM_SPRITE_CELLS 				// Use your own sprite cell luts from custom_sprite_cells.h
//#define CPC_CUSTOM_KEYS 					// (CPC) def_keys / def_keys_joy in cpc_keys.h instead of cpc.h's
//#define ENEMS_CELL_OFFSET 		8 		// If the above is defined, this is the 1st cell for the enemies.

// Enemies format
// --------------
//#define PACKED_ENEMS
//#define FIXED_ENEMS_LIMITS
//#define INDEXED_ENEMS

//#define DEBUG_NAVIGATOR 					// s + directions to navigate the map. Never in a release!

// ============================================================================
// III. Screen configuration
// ============================================================================

#define VIEWPORT_X					1		//
#define VIEWPORT_Y					1		// Viewport character coordinates
#define LIFE_X						8		//
#define LIFE_Y						22		// MORALE
#define OBJECTS_X					16		//
#define OBJECTS_Y					22		// TIME (flags [OBJECT_COUNT])
//#define OBJECTS_ICON_X			9		// 
//#define OBJECTS_ICON_Y			21		// Objects icon character coordinates (use with ONLY_ONE_OBJECT)
//#define KEYS_X						17		//
//#define KEYS_Y						0		// Keys counter character coordinates
//#define KILLED_X					20		//
//#define KILLED_Y					21		// Kills counter character coordinates
//#define ITEM_X 					7		// 
//#define ITEM_Y 					0 		//
//#define ITEM_FLAG 				0 		// Show item @ flag
#define TEXT_X 						7		//
#define TEXT_Y 						21		// TEXT from the script: the room name bar
#define TEXT_A 						87		// 2*8+7+64: bright yellow on red
//#define CPC_TEXT_NEWLINE 				// (CPC) draw_text: '%' is a new line, as on the ZX (else it's char 37)
//#define CPC_CORTINA 					// (CPC, MODE_0) cortina () slides the screen out to black, as on the ZX (else nothing)
//#define CPC_BEHIND_TILES 				// (CPC, links cpcrslib_fg_mt) The tiles drawn over the sprites: behindtilemasks.h
//#define TITLE_VERSION_Y 			12 		// Row of the version text in the title screen (12 if undefined)
//#define MODE_0_NIBBLE 				// (CPC_DIRTY, MODE_0) 16 pens for tiles and sprites, masked sprites
//#define TRANSPARENT_PEN 			0	// (MODE_0_NIBBLE) the sprites' transparent pen
//#define CPC_SCREEN_80 				// (CPC_DIRTY) standard 80 x 200 screen (screens: mkts_om mode=scr)
//#define CD_GEOMETRY 				// (CPC_DIRTY, MODE_0) sprite sizes per slot: cd_geom [] (lines, bytes) in your code
//#define CD_CACHE_END 			0xB500	// (CPC_DIRTY, CD_GEOMETRY) end of the sprite caches (they start at B000)
//#define CHR_MAPPED_TILES 				// tile t = 4 chars from tile_map [t*8..] (mkts_om tile maps: attr, char x 4; CPC_DIRTY: 4 patterns)
//#define TILE_ATTR_MASK 				// (ZX, CHR_MAPPED_TILES) tiles drawn with (attr & tile_attr_and) | tile_attr_or
//#define VARIABLE_MAP_W 				// map width per level in map_w; MAP_W x MAP_H only sizes the arrays
//#define DIGIT_BASE 				16		// (ZX, CPC_DIRTY) character of '0' for the HUD numbers
//#define GAME_OVER_TEXT 			my_text	// char array (codes + 32, 0-ended) for game over; default "GAME OVER!"
//#define USE_AUTO_SHADOWS				// Automatic shadows made of darker attributes
//#define USE_AUTO_TILE_SHADOWS			// Automatic shadows using specially defined tiles 32-47.
//#define UNPACKED_MAP					// Full, uncompressed maps. Shadows settings are ignored.

// The two inventory slots are drawn by the script with PRINT TILE at
// (26, 22) and (29, 22), the camp's current routine is printed by
// custom.h at (1, 23), and the room name (script TEXT, 18 chars centred)
// goes in the red bar at (7, 21).

#define RLE_MAP 					53 	// Map converted with rle53map (tiles 0-31)
//#define MAPPED_TILESETS 				// RLE_MAP: tile = tileset_mappings [tile] (pointer to 16 bytes you set)
//#define CUSTOM_RENDERER 				// RLE_MAP, packed maps: custom_renderer () may change each tile before it is drawn
//#define CUSTOM_CLEAR_TILE 			// custom_clear_tile () sets _t, _n: what an opened lock leaves (default tile 0)
//#define NO_MASKS		sp_OR_SPRITE 	// Sprites are rendered using OR instead of masks.
//#define PLAYER_TALL 					// (ZX, NO_MASKS) 16x24 player (speccy/player.h, sprcnv2 tall), 8 px above its box
//#define BIG_SPRITES 					// 16x32 player and enemies, 16 px above their 16x16 box (CPC: with CD_GEOMETRY)
//#define BIG_SPR_FRAME0 		spr_tall 	// (ZX, BIG_SPRITES) the frame the big sprites are created with
//#define PLAYER_SPR_DX 			_my_dx	// (ZX) a byte of yours: x of the player's sprite relative to gpx
//#define PLAYER_ALTERNATE_ANIMATION	// If defined, animation is 1,2,3,1,2,3... 
#define NO_ALT_BG 						// No subs 0 for 19 at random
//#define HOTSPOTS_FIRST_TILE		32 	// Override default value of 16
//#define REVERSE_OBJECT_COUNT 			// Count objects left rather than objects got
//#define ENABLE_ANIMATED_TILES 	46  // Must be EVEN
//#define TILANIM_PERIOD 			16  // Must be power of two
#define NO_TITLE_VERSION 				// (pantallas.h) don't print "MK1 V3.2" over the title art
//#define CPC_SCREENS_SUFFIX 				// (CPC) screens are titlec_cpc.bin, marcoc_cpc.bin, endingc_cpc.bin (ZX + CPC games)
//#define NO_PAL_MAP 						// For CPC, with AUTO_SPLIT, only one pal (my_inks)

// ============================================================================
// IV. Player movement configuration
// ============================================================================

#define PLAYER_MAX_VY_CAYENDO	512 	// (side view only)
#define PLAYER_G				32
#define PLAYER_VY_INICIAL_SALTO 192
#define PLAYER_MAX_VY_SALTANDO	312
#define PLAYER_INCR_SALTO		32
#define PLAYER_INCR_JETPAC		32
#define PLAYER_MAX_VY_JETPAC	256

#define PLAYER_MAX_VX			128 	// 2 px/frame walking
#define PLAYER_AX				32		// Quick to start...
#define PLAYER_RX				64		// ...and quick to stop.

// ============================================================================
// V. Tile behaviour
// ============================================================================

// 0 = Walkable, 8 = Obstacle, 128 = Special (fires SPECIAL TILE TOUCHED):
// doors (7), tunnel hatch (19), ladders (20), solitary cell door (27).
// Items (32-42) are walkable: they are picked up with the action key.
// This table is regenerated by comp.sh from map/behs.txt (exported by
// Aportador), so edit the behaviours in the .apor project.

unsigned char comportamiento_tiles [] = {
	0, 0, 8, 8, 8, 8, 8, 128, 0, 8, 8, 8, 8, 8, 8, 8,
	0, 8, 8, 128, 128, 8, 8, 8, 0, 0, 0, 128, 8, 8, 0, 8,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 128, 8
};
