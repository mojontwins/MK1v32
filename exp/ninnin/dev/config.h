// MTE MK1 v3.2
// Copyleft 2011, 2026 by The Mojon Twins

// config.h - Nin Nin (CPC, mode 1, CPC_DIRTY)

#define MIN_FAPS_PER_FRAME 			2		// 50 / N fps if possible. Nin Nin: 25 Hz; physics below are for 2.
//#define MODE_128K_DUAL 					// ZX: on a 128K, WYZ music & AY effects from RAM1 (see speccy.h)
//#define SFX_IDLE_PLAYER 					// ZX: non blocking beeper effects in the idle frame time (sfx_player.h)
//#define SFX_MIN_SLICE 			1500 	// ZX: with SFX_IDLE_PLAYER, minimum sound per frame (~21 T-states units)
//#define WYZ_FX_CHANNEL 			0 		// CPC: effects over channel A (drums on B), as the original
//#define WYZ_SONG_BUFFER 			0x8DB0 	// CPC: biggest song unpacked (title, 579 bytes) ends at 0x9000
//#define WYZ_CUSTOM_NOTES 					// CPC: the game's note table, in wyz/notas.h
//#define WYZ_CUSTOM_EFFECTS_TABLE 			// CPC: TABLA_EFECTOS is in wyz/efectos.h (more than 10 effects)
#define BLACK_PEN		 			1		// For CPC, which pen is black? (pen 1 in every level palette)
//#define AUTO_SPLIT 						// For CPC, but hud must be 32 raster on top and MODE 1
//#define ALWAYS_SPLIT 						// Useful for DIRECT_TO_PLAY
//#define CUSTOM_SCREENS 					// title_screen (), game_over (), game_ending () (and the screens) are yours: custom_screens.h
//#define NO_TITLE_VERSION 				// Don't print "MK1 V3.2" over the title art
//#define CPC_SCREENS_SUFFIX 				// (CPC) screens are titlec_cpc.bin, marcoc_cpc.bin, endingc_cpc.bin (ZX + CPC games)
//#define NO_PAL_MAP 						// For CPC, with AUTO_SPLIT, only one pal (my_inks)

#include "nn_load.h"						// this load: levels, sizes (hand-written)

// TURN THIS OFF FOR RELEASE!!!!
//#define DEBUG_NAVIGATOR 					// s + directions (ZX) or x + directions (CPC) to nav map
//#define PACKED_ENEMS 						// Store x1, y1, x2, y2 as two XY bytes.
//#define FIXED_ENEMS_LIMITS  				// If x1, y1, x2, y2 NEVER change.
//#define INDEXED_ENEMS 					// Don't include empty enems & use index

// ============================================================================
// I. General configuration
// ============================================================================

#define DIRECT_TO_PLAY 						// The title screen has the frame: no s_marco

#define MAP_W						NN_MAP_W	// arrays for the largest map (VARIABLE_MAP_W)
#define MAP_H						NN_MAP_H	//
#define SCR_INICIO					level_scr_ini	// Initial screen (per level)
#define PLAYER_INI_X				level_ini_x		//
#define PLAYER_INI_Y				level_ini_y		// Initial tile coordinates
//#define SCR_FIN 					99		// Last screen. 99 = deactivated.
//#define PLAYER_FIN_X				99		//
//#define PLAYER_FIN_Y				99		// Player tile coordinates to finish game
#define PLAYER_NUM_OBJETOS			1		// Nin Nin: the onigiri ends the level
//#define WIN_ON_KILLS				20		// Win when player.killed reaches this (ANDed with the above if defined)
#define PLAYER_LIFE 				10		// Max and starting life gauge.
#define PLAYER_REFILL				1		// Life recharge
//#define PLAYER_PUSH_BOXES 				// If defined, tile #14 is pushable

// ============================================================================
// II. Engine type
// ============================================================================

//#define DEACTIVATE_KEYS					// If defined, keys are not present.
//#define FIRE_TO_USE_KEY 					// If defined, press fire to use key.
//#define DEACTIVATE_OBJECTS				// If defined, objects are not present.
//#define ONLY_ONE_OBJECT					// If defined, only one object can be carried at a time.
//#define OBJECT_COUNT				1		// Defines which FLAG will be used to store the object count.
//#define DEACTIVATE_REFILLS				// If defined, no random refills.
//#define DEACTIVATE_EVIL_TILE				// If defined, no killing tiles (behaviour 1) are detected.
//#define PLAYER_BOUNCES						// If defined, collisions make player bounce
#define PLAYER_FLICKERS 				 	// If defined, collisions make player flicker instead.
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
//#define ENEMIES_MAY_DIE

#define ENABLE_CUSTOM_ENEMS					// Nin Nin's enemies: custom.h / nn_enems.h
//#define ACTIVATE_SCRIPTING				// Activates msc scripting and flag related stuff.
//#define SCRIPTING_DOWN					// Use DOWN as the action key.
//#define SCRIPTING_KEY_M					// Use M as the action key instead.
											// If none are selected, FIRE is used.
//#define NO_INDEXED_SCRIPTING 				// You aren't using * SCREEN * sections.
//#define ENABLE_ENCODED_TEXT 				// Add support for TEXT BOX
//#define ENABLE_DIALOG						// Add support for DIALOG
//#define PLAYER_MOGGY_STYLE				// Enable top view.
//#define FAKE_SIDE_VIEW 					// For gravity 0 games! Needs PLAYER_MOGGY_STYLE enabled.

#define PLAYER_HAS_JUMP 					// If defined, player is able to jump.
//#define PLAYER_JUMP_FIRE_ONLY				// Won't jump with UP, only FIRE
#define JUMP_ON_UP_ONLY 					// Jump with UP only: FIRE punches (the hitter)
//#define PLAYER_JUMP_FRAMES 		8		// Frames of thrust while the jump key is held (default 8)
//#define PLAYER_VSTRETCH_BG 		8		// The player's box goes this much higher against tiles (tall players)
//#define PLAYER_VSTRETCH_FG 		8		// ... and against enemies
//#define ENEMS_VSTRETCH_FG 		8		// The enemies' boxes go this much higher against the player
//#define PLAYER_HAS_JETPAC 				// If defined, player can thrust a vertical jetpac
//#define PLAYER_KILLS_ENEMIES		  		// If defined, stepping on enemies kills them
//#define PLAYER_MIN_KILLABLE 		3		// Only kill enemies with id >= PLAYER_MIN_KILLABLE
#define ENEMIES_CAN_DIE						// enems_kill () + KILLED counter (the hitter kills)
#define SIMPLE_PLATFORMS 					// No type 4 tiles or no type 8s over type 4s.
//#define AVOID_PLATFORM_HOP 				// Only works if SIMPLE_PLATFORMS is DISABLED!
//#define JUMP_DOWN_PLATFORM 				// Use down on type 4s to jump down.
//#define DEACTIVATE_MOVING_PLATFORMS 		// No moving platforms, type 4s are normal linear.

#define PLAYER_CUSTOM_VENG 					// The jump (Nin Nin's) and swim engines, custom.h
#define PLAYER_CUSTOM_HENG 					// Ice and quicksand (nn_play.h)
#define PLAYER_CUSTOM_FRAME 				// Walk / jump / swim frames
//#define PLAYER_CUSTOM_FRAME_PTR 			// player_custom_frame_ptr () sets player.next_frame (any frame, a flip buffer...)
//#define PLAYER_CUSTOM_MOVE 				// Replace physics + collision (addons/ramiro.h)
#define PLAYER_CUSTOM_BG_HIT 				// Killing tiles: respawn on the last safe place (nn_play.h)
//#define PLAYER_MOVE_OVERRIDE 				// Call to player_move_override before move
//#define ENABLE_CUSTOM_MAP_RENDERER 		// Implement your own map renderer / map data.
//#define ENABLE_CUSTOM_HOTSPOTS 			// Add your own hotspots!
//#define ENABLE_CUSTOM_FLICK 				// define flick_* in custom_flicks.h, return 0 to override flick
//#define ENABLE_CUSTOM_CODE 				// Enables entering_screen () & before_vsync ()
#define ENABLE_CUSTOM_SPRITES 				// cocos, the punch, explosions
//#define NUMBLOCKS 				40		// (ZX) splib2 blocks: raise 10 per 16x16 / 5 per 8x8 custom sprite
#define MAX_CUSTOM_SW_SPRITES		4		// (CPC) sprite slots for you, from SP_CUSTOM_BASE
#define ENABLE_CUSTOM_GAME_START 			// custom_game_start () when a game starts
#define ENABLE_CUSTOM_SCREEN_ENTER 			// custom_screen_enter () after a screen is set up
#define ENABLE_CUSTOM_PRE_MOVE 				// custom_pre_move () every frame: keys read, enemies done, player not moved yet
#define ENABLE_CUSTOM_LEVELS 				// custom_level_setup () before each game/level, custom_level_won () to go on

#define CUSTOM_SPRITE_CELLS 				// Use your own sprite cell luts from custom_sprite_cells.h
//#define CPC_CUSTOM_KEYS 					// (CPC) def_keys / def_keys_joy in cpc_keys.h instead of cpc.h's
#define ENEMS_CELL_OFFSET 			8 		// (CUSTOM_SPRITE_CELLS) enemy frames: sprite_cells [8..]

// ============================================================================
// III. Screen configuration
// ============================================================================

#define VIEWPORT_X					1		//
#define VIEWPORT_Y					2		// Viewport character coordinates
#define LIFE_X						3		//
#define LIFE_Y						0		// Life gauge counter character coordinates
//#define OBJECTS_X					11		//
//#define OBJECTS_Y					0		// Objects counter character coordinates
//#define OBJECTS_ICON_X			9		// 
//#define OBJECTS_ICON_Y			21		// Objects icon character coordinates (use with ONLY_ONE_OBJECT)
//#define KEYS_X						17		//
//#define KEYS_Y						0		// Keys counter character coordinates
//#define KILLED_X					20		//
//#define KILLED_Y					21		// Kills counter character coordinates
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
//#define CD_GEOMETRY 				// (CPC_DIRTY, MODE_0) sprite sizes per slot: cd_geom [] (lines, bytes) in your code
//#define CD_CACHE_END 			0xB500	// (CPC_DIRTY, CD_GEOMETRY) end of the sprite caches (they start at B000)
#define DIGIT_BASE 					16		// '0' in the font
#define GAME_OVER_TEXT 				"GAME OVER!"	// the font is ASCII from 32
//#define USE_AUTO_SHADOWS				// Automatic shadows made of darker attributes
//#define USE_AUTO_TILE_SHADOWS			// Automatic shadows using specially defined tiles 32-47.
//#define UNPACKED_MAP					// Full, uncompressed maps. Shadows settings are ignored.

// (CPC) build with -DCPC_DIRTY for the renderer without superbuffer (cpc_dirty.h)
#define CHR_MAPPED_TILES 					// CPC_DIRTY: tile t = 4 patterns from tile_map [t*4..]
//#define TILE_ATTR_MASK 				// (ZX, CHR_MAPPED_TILES) tiles drawn with (attr & tile_attr_and) | tile_attr_or
#define VARIABLE_MAP_W 						// map width per level in map_w; MAP_W x MAP_H only sizes the arrays
#define RLE_MAP 					44 		// RLE44 maps, 4-bit level tiles
#define MAPPED_TILESETS 					// tile = tileset_mappings [tile]: 16 of the 48 per level
#define CUSTOM_RENDERER 					// custom_renderer () adds the detail (nn_renderer.h)
#define NO_ALT_BG 							// No subs 0 for 19 at random
//#define HOTSPOTS_FIRST_TILE		32 	// Override default value of 16
//#define REVERSE_OBJECT_COUNT 			// Count objects left rather than objects got
//#define ENABLE_ANIMATED_TILES 	46  // Must be EVEN
//#define TILANIM_PERIOD 			16  // Must be power of two
#define CUSTOM_CLEAR_TILE 					// an opened lock leaves the level's background tile
//#define NO_MASKS		sp_OR_SPRITE 	// Sprites are rendered using OR instead of masks.
//#define PLAYER_TALL 					// (ZX, NO_MASKS) 16x24 player (speccy/player.h, sprcnv2 tall), 8 px above its box
//#define BIG_SPRITES 					// 16x32 player and enemies, 16 px above their 16x16 box (CPC: with CD_GEOMETRY)
//#define BIG_SPR_FRAME0 		spr_tall 	// (ZX, BIG_SPRITES) the frame the big sprites are created with
//#define PLAYER_SPR_DX 			_my_dx	// (ZX) a byte of yours: x of the player's sprite relative to gpx
//#define PLAYER_ALTERNATE_ANIMATION	// If defined, animation is 1,2,3,1,2,3... 

// ============================================================================
// IV. Player movement configuration
// ============================================================================

// From the NES game (60 Hz, 1/16 px) to 25 Hz, 1/64 px: speeds x 2.4 x 4,
// accelerations x 5.76 x 4.

#define PLAYER_MAX_VY_CAYENDO	614 	// NES 64
#define PLAYER_G				92		// NES 4

#define PLAYER_VY_INICIAL_SALTO 192		// (engine's jump, not used: PLAYER_CUSTOM_VENG)
#define PLAYER_MAX_VY_SALTANDO	312 	//
#define PLAYER_INCR_SALTO		32		//
//#define PLAYER_INCR_JETPAC		32		// Vertical jetpac gauge
//#define PLAYER_MAX_VY_JETPAC	256 	// Max vertical jetpac speed

#define PLAYER_MAX_VX			307 	// NES 32
#define PLAYER_AX				69		// NES 3
#define PLAYER_RX				92		// NES 4

// Nin Nin's jump and swim (custom.h)
#define PLAYER_G_JUMPING 		23		// NES 1
#define PLAYER_VY_JUMP_INITIAL 	499		// NES 52
#define PLAYER_VY_JUMP_STEPS 	7		// NES 16 frames
#define PLAYER_VY_JUMP_RELEASE 	230		// NES 24
#define PLAYER_AY_SWIM			46		// NES 2
#define PLAYER_VY_SWIM_MAX		154		// NES 16

// ============================================================================
// V. Tile behaviour
// ============================================================================

// comportamiento_tiles [] (48 tiles) is in nn_levels.h (generated). Nin Nin's
// values: 1 kills, 2 quicksand, 4 platform, 8 obstacle, 10 lock, 24 breakable,
// 40 / 41 conveyor left / right, 72 ice, 48 spring, 128 coin.
