// Nin Nin CPC - the level blobs and palettes. Hand-written; the blobs are
// made by comp_cpc.sh / comp_cpc.bat with the MK1 utils, named after the
// level's number in the game (cpc/lvl7_area.zx0 is level 7, the third of
// load 2), so the two loads don't overwrite each other's.

// Per level of this load (zx0): the level area (locks, enemies + hotspots,
// map) and the level's sprite cells. Both loads have 5 levels (NN_LEVELS).
extern unsigned char nn_area0 [], nn_area1 [], nn_area2 [], nn_area3 [], nn_area4 [];
extern unsigned char nn_spr0 [], nn_spr1 [], nn_spr2 [], nn_spr3 [], nn_spr4 [];
#asm
	#if NN_LOAD == 1
	._nn_area0
		BINARY "cpc/lvl0_area.zx0"
	._nn_spr0
		BINARY "cpc/lvl0_spr.zx0"
	._nn_area1
		BINARY "cpc/lvl1_area.zx0"
	._nn_spr1
		BINARY "cpc/lvl1_spr.zx0"
	._nn_area2
		BINARY "cpc/lvl2_area.zx0"
	._nn_spr2
		BINARY "cpc/lvl2_spr.zx0"
	._nn_area3
		BINARY "cpc/lvl3_area.zx0"
	._nn_spr3
		BINARY "cpc/lvl3_spr.zx0"
	._nn_area4
		BINARY "cpc/lvl4_area.zx0"
	._nn_spr4
		BINARY "cpc/lvl4_spr.zx0"
	#else
	._nn_area0
		BINARY "cpc/lvl5_area.zx0"
	._nn_spr0
		BINARY "cpc/lvl5_spr.zx0"
	._nn_area1
		BINARY "cpc/lvl6_area.zx0"
	._nn_spr1
		BINARY "cpc/lvl6_spr.zx0"
	._nn_area2
		BINARY "cpc/lvl7_area.zx0"
	._nn_spr2
		BINARY "cpc/lvl7_spr.zx0"
	._nn_area3
		BINARY "cpc/lvl8_area.zx0"
	._nn_spr3
		BINARY "cpc/lvl8_spr.zx0"
	._nn_area4
		BINARY "cpc/lvl9_area.zx0"
	._nn_spr4
		BINARY "cpc/lvl9_spr.zx0"
	#endif
#endasm
unsigned char *lvl_area [] = { nn_area0, nn_area1, nn_area2, nn_area3, nn_area4 };
unsigned char *lvl_spr [] = { nn_spr0, nn_spr1, nn_spr2, nn_spr3, nn_spr4 };

// The 4 inks of every level (mkts_om mode=pals of gfx/cpc/palN.png), all ten:
// nn_pal [] goes by the level's number in the game (nn_l). DE NADAL's surface
// screens use THE BOSQUE's.
#include "cpc/lvl0_pal.h"
#include "cpc/lvl1_pal.h"
#include "cpc/lvl2_pal.h"
#include "cpc/lvl3_pal.h"
#include "cpc/lvl4_pal.h"
#include "cpc/lvl5_pal.h"
#include "cpc/lvl6_pal.h"
#include "cpc/lvl7_pal.h"
#include "cpc/lvl8_pal.h"
#include "cpc/lvl9_pal.h"
unsigned char *nn_pal [] = {
	lvl0_pal, lvl1_pal, lvl2_pal, lvl3_pal, lvl4_pal,
	lvl5_pal, lvl6_pal, lvl7_pal, lvl8_pal, lvl9_pal
};
#define nn_pal_surface 	lvl0_pal
