# MK1 v3.2 exp

`exp/src` es el MK1 v3.2 vanilla (`/src`) con una capa de añadidos para portar juegos
de otros sistemas: hooks para sustituir partes del motor, varios niveles por carga,
sprites propios y más grandes, tiles hechos de cualquier carácter y un backend de CPC sin
superbuffer (`CPC_DIRTY`). Todo lo del vanilla sigue valiendo tal cual: el manual es
`docs/manual_32.md`, y aquí sólo está lo que añade el exp.

**Cada añadido va detrás de una opción de `config.h`, apagada por defecto.** Con todas
apagadas, un juego compilado con `exp/src` sale byte a byte igual que con `/src`.

Juegos hechos con él, en `exp/`: Uwol, Nanako, Camp Escape (`greatesc`), Ramiro 1 y 2
(`ramiros/games`), Sir Ababol 2 (`sa2`), Yun, Nin Nin y Punchy. Sus README cuentan qué
opciones usa cada uno; son el mejor ejemplo de casi todo lo que hay aquí.

## Archivos de motor y archivos del juego

`engine_files.txt` lista los archivos de `dev/` que son motor: `churromain.c`,
`definitions.h`, `engine.h`, `mainloop.h`, `pantallas.h`, `cpc.h`, `speccy.h`,
`cpc_dirty.h`, `zx0.h`, los reproductores (`speccy/sfx_player.h`, `wyz/wyz_player.h`) y
los cargadores genéricos de `system/`. Un juego lleva una copia exacta de ellos. Todo lo
demás de `dev/` es del juego: `config.h`, `custom.h`, `extern.h`, `custom_flick.h`,
`custom_sprite_cells.h`, `custom_screens.h`, `cpc_keys.h`, `music.h`, las canciones y
efectos de `wyz/`, sus archivos propios y todo lo que se genera al convertir.

Si un juego necesita cambiar un archivo de motor, el cambio va marcado con principio y
fin:

```c
	// UWOL ONLY: why
	...
	// UWOL ONLY END
```

o, para una sola línea, con la marca al final de esa línea. Cada bloque marcado se apunta
en el README del juego. Lo que sirva a más de un juego no se marca: pasa a ser una opción
o un hook del exp.

`exp/check_engine.py [JUEGO...]` compara los archivos de motor de cada juego con los de
`exp/src` (sin contar finales de línea) y avisa de cualquier diferencia que no esté
dentro de un bloque marcado. Sin argumentos revisa todos los juegos de `exp/`.

Al actualizar el motor de un juego se copian los archivos de `engine_files.txt` de
`exp/src/dev` a su `dev/` (los que tengan bloques marcados, fusionándolos), y se añaden a
su `config.h` las opciones nuevas, comentadas, para que tenga las mismas líneas que el de
`exp/src`.

## Instalación

Además de lo del vanilla, los juegos `CPC_DIRTY` necesitan la librería `cpcdirty`
(`exp/lib/cpcdirty`, ver su `README.md`): `exp/lib/updatelib.bat` instala las librerías
del vanilla y ésta en el z88dk. Esos juegos enlazan con `-lcpcdirty` en lugar de
`-lcpcrslib_mt`.

Las herramientas de `utils/` son las de `src/utils`, con opciones añadidas (ver
[Herramientas](#herramientas)).

## Opciones de `config.h`

En el `config.h` de `exp/src` están todas, comentadas y con su descripción en una línea.

### Pantallas y victoria

| Opción | Qué hace |
|---|---|
| `CUSTOM_SCREENS` | `pantallas.h` incluye tu `custom_screens.h` en lugar de su título, game over y final ([abajo](#custom_screens)). |
| `NO_TITLE_VERSION` | No escribe "MK1 V3.2" sobre el título. |
| `CPC_SCREENS_SUFFIX` | (CPC) Las pantallas son `titlec_cpc.bin`, `marcoc_cpc.bin` y `endingc_cpc.bin`, para que un juego de ZX y CPC tenga las dos versiones en `dev/`. |
| `WIN_ON_KILLS n` | La partida se gana cuando `player.killed` llega a `n`. Sin scripting se combina con AND con `PLAYER_NUM_OBJETOS` y `SCR_FIN` (todas las definidas tienen que cumplirse); con scripting, con OR con `WIN GAME`. |
| `GAME_OVER_TEXT arr` | El texto del game over: un array tuyo con los caracteres más 32 (`draw_text` resta 32), terminado en 0. Para charsets sin la fuente ASCII. |

### Movimiento y enemigos

| Opción | Qué hace |
|---|---|
| `JUMP_ON_UP_ONLY` | El salto va sólo en ARRIBA, como con `PLAYER_CAN_FIRE`, pero sin motor de disparos: FUEGO queda libre para tu código. |
| `PLAYER_JUMP_FRAMES n` | Cuántos frames dura el empuje del salto mientras se mantiene la tecla (8 si no lo defines). |
| `ENEMIES_CAN_DIE` | Los enemigos pueden morir (`enems_kill ()`, el contador `player.killed` y el marcador `KILLED_X`) sin que pisarlos los mate: para matarlos desde `custom.h` (con burbujas, por ejemplo). Activa `ENEMIES_MAY_DIE`. |
| `PLAYER_VSTRETCH_BG n` | La caja del jugador sube `n` píxeles contra el escenario: el choque hacia arriba y el horizontal miran 3 filas de tiles. Para jugadores altos. |
| `PLAYER_VSTRETCH_FG n` | Lo mismo contra los enemigos. |
| `ENEMS_VSTRETCH_FG n` | La caja de los enemigos sube `n` píxeles contra el jugador. |

### Hooks

Cada una activa la llamada a funciones tuyas de `custom.h`; ver [Hooks](#hooks).

| Opción | Funciones |
|---|---|
| `ENABLE_CUSTOM_GAME_START` | `custom_game_start ()` |
| `ENABLE_CUSTOM_SCREEN_ENTER` | `custom_screen_enter ()` |
| `ENABLE_CUSTOM_PRE_MOVE` | `custom_pre_move ()` |
| `ENABLE_CUSTOM_LEVELS` | `custom_level_setup ()`, `custom_level_won ()` |
| `ENABLE_CUSTOM_SPRITES` | `custom_sprites_create ()`, `custom_sprites_render ()`, `custom_sprites_hide ()` |
| `CUSTOM_RENDERER` | `custom_renderer ()` |
| `CUSTOM_CLEAR_TILE` | `custom_clear_tile ()` |
| `PLAYER_CUSTOM_FRAME_PTR` | `player_custom_frame_ptr ()` |

`PLAYER_CUSTOM_MOVE` (`player_custom_move ()`, el motor del jugador entero) es del vanilla:
está en el manual.

### Sprites

| Opción | Qué hace |
|---|---|
| `NUMBLOCKS n` | (ZX) Bloques de splib2 (40 si no lo defines). Súbelo 10 por cada sprite propio de 16x16 y 5 por cada uno de 8x8. |
| `MAX_CUSTOM_SW_SPRITES n` | (CPC) Huecos de sprite para ti, desde `SP_CUSTOM_BASE`. |
| `PLAYER_TALL` | (ZX, `NO_MASKS`) Jugador de 16x24 (`speccy/player.h`, de `sprcnv2 ... tall label=player`), dibujado 8 píxeles por encima de su caja de 16x16. |
| `BIG_SPRITES` | Jugador y enemigos de 16x32, dibujados 16 píxeles por encima de su caja de 16x16. En ZX los sprites tienen 5 filas y se crean con `BIG_SPR_FRAME0`; en CPC, con `CD_GEOMETRY`. |
| `BIG_SPR_FRAME0 f` | (ZX, `BIG_SPRITES`) El frame con el que se crean los sprites grandes. |
| `PLAYER_SPR_DX v` | (ZX) Un byte tuyo: la x del sprite del jugador respecto a `gpx` (para frames más anchos que el cuerpo, como un puñetazo). |

### Tiles y mapas

| Opción | Qué hace |
|---|---|
| `CHR_MAPPED_TILES` | Un tile son cuatro caracteres cualesquiera, de `tile_map` ([abajo](#tiles-hechos-de-cualquier-carácter)). |
| `TILE_ATTR_MASK` | (ZX, con `CHR_MAPPED_TILES`) Los atributos se pintan como `(attr & tile_attr_and) \| tile_attr_or`. |
| `DIGIT_BASE n` | (ZX, `CPC_DIRTY`) El carácter del `0` para los números del marcador (16 con la fuente ASCII de siempre). |
| `VARIABLE_MAP_W` | El ancho del mapa es la variable `map_w`, que pones tú; `MAP_W` x `MAP_H` sólo dimensionan los arrays. |
| `MAPPED_TILESETS` | (`RLE_MAP`) Cada tile leído del mapa pasa por `tileset_mappings [tile]`, un puntero tuyo a 16 bytes: varios tilesets con un solo mapa de 16 tiles. |

### CPC sin superbuffer

| Opción | Qué hace |
|---|---|
| `MODE_0_NIBBLE` | (`CPC_DIRTY`, `MODE_0`) Modo 0 de 16 tintas compartidas, sprites con máscara. |
| `TRANSPARENT_PEN n` | (`MODE_0_NIBBLE`) El pen transparente de los sprites (0 si no lo defines). |
| `CPC_SCREEN_80` | (`CPC_DIRTY`) La pantalla normal de 80 x 200 en lugar de la de MK1. |
| `CD_GEOMETRY` | (`CPC_DIRTY`, `MODE_0`) Un tamaño por hueco de sprite: `cd_geom []` en tu código. |
| `CD_CACHE_END` | (`CD_GEOMETRY`) Dónde acaban las cachés de sprite (empiezan en B000). |
| `CPC_CUSTOM_KEYS` | Las teclas por defecto salen de tu `cpc_keys.h` ([abajo](#cpc_custom_keys)). |

`CPC_DIRTY` no es una opción de `config.h` sino de la línea de compilación: ver [CPC sin
superbuffer](#cpc-sin-superbuffer-cpc_dirty).

## Hooks

| Hook | Cuándo | Qué puede tocar |
|---|---|---|
| `custom_game_start ()` | al empezar cada partida (y cada nivel, con `ENABLE_CUSTOM_LEVELS`), con jugador, hotspots, enemigos y `n_pant` inicializados, antes de pintar la primera pantalla | tu estado; el del jugador (vida, orientación...) |
| `custom_screen_enter ()` | al final de `draw_scr ()`: pantalla pintada, enemigos preparados, scripts de entrada ejecutados | `on_pant` aún es la pantalla anterior (0xff en la primera) |
| `custom_pre_move ()` | cada frame al principio de `move ()`, después de leer el teclado | enemigos y plataformas ya movidos (`player.gotten`, `ptgmx`, `ptgmy`); lo que pongas en `player.vy`, `ptgmx`, `ptgmy` pasa por la gravedad, el salto y las colisiones |
| `custom_level_setup ()` | antes de cada partida y de cada nivel, después del título y el marco, antes de inicializar jugador, hotspots, cerrojos y enemigos | cargar el nivel encima de los arrays del motor |
| `custom_level_won ()` | al cumplirse la condición de victoria | devuelve 1 para pasar al siguiente nivel, 0 para el final |
| `custom_sprites_create ()` | una vez, al arrancar, tras crear los sprites del motor | ZX: `sp_CreateSpr`; CPC: `sp_sw [SP_CUSTOM_BASE + n]` |
| `custom_sprites_render ()` | cada frame, al final de `render_all_sprites ()` | mover tus sprites |
| `custom_sprites_hide ()` | en `saca_a_todo_el_mundo_de_aqui ()` | sacarlos de pantalla |
| `custom_renderer ()` | para cada tile de una pantalla nueva, antes de pintarlo | `_t` (y su comportamiento) |
| `custom_clear_tile ()` | al abrir un cerrojo, y al pintar una pantalla con cerrojos ya abiertos | pone `_t` y `_n`: el tile y el comportamiento que deja |
| `player_custom_frame_ptr ()` | cada frame, en vez de `player.next_frame = sprite_cells [player.frame]` | `player.next_frame` (con `player.frame` ya elegido) |

### Inicio de partida, entrada en pantalla y antes de mover

```c
	void custom_game_start (void);     // ENABLE_CUSTOM_GAME_START
	void custom_screen_enter (void);   // ENABLE_CUSTOM_SCREEN_ENTER
	void custom_pre_move (void);       // ENABLE_CUSTOM_PRE_MOVE
```

`custom_pre_move ()` es la forma de llevar al jugador con algo que no es un enemigo (una
corriente, una cinta) sin reescribir el eje vertical con `PLAYER_CUSTOM_VENG`: la
gravedad se suma después, y el salto y las colisiones del motor siguen funcionando.

### Varios niveles por carga

```c
	void custom_level_setup (void);          // ENABLE_CUSTOM_LEVELS
	unsigned char custom_level_won (void);   // ENABLE_CUSTOM_LEVELS
```

En `custom_level_setup ()` descomprimes mapa, enemigos, hotspots, cerrojos y
comportamientos encima de los arrays del motor (`mapa`, `malotes`, `hotspots`,
`cerrojos`, `comportamiento_tiles`) y pones las variables que uses en `SCR_INICIO`,
`PLAYER_INI_X`, `PLAYER_INI_Y` y `WIN_ON_KILLS`. `mapcnv` y `ene2h` con `bin` escriben
esos datos en crudo, y con `screens=n` los rellenan hasta `n` pantallas para que niveles
de distinto tamaño compartan la misma memoria.

Si `custom_level_won ()` devuelve 1 no hay pantalla final: el bucle vuelve a empezar sin
título y llama otra vez a `custom_level_setup ()`. El nivel lo llevas tú, y también si
vienes de pasar uno: el motor borra `level_continue` antes de volver a empezar, así que
no sirve en `custom_level_setup ()`. Sir Ababol 2, Yun y Nin Nin llevan su propio
`level_cont`, lo ponen a 1 en `custom_level_won ()` y a 0 cuando lo han leído (por
ejemplo en `custom_game_start ()`, para conservar la vida entre niveles).

### Sprites propios

```c
	void custom_sprites_create (void);
	void custom_sprites_render (void);
	void custom_sprites_hide (void);
```

En el Spectrum creas los sprites con `sp_CreateSpr` como hace `speccy.h` (y llamas a
`fix_sprites` para la tercera columna), los mueves con `SPMoveSprAbs` y subes
`NUMBLOCKS`. En el CPC defines `MAX_CUSTOM_SW_SPRITES` y tus sprites son
`sp_sw [SP_CUSTOM_BASE + n]`.

### `custom_renderer ()`

```c
	void custom_renderer (void) {
		// _t: the tile about to be drawn; rdi its index (0-149), rdx / rdy its
		// char coordinates in the viewport
	}
```

Cambia `_t` para pintar otra cosa; su comportamiento va con él (a `map_attr` y
`map_buff`). Con `RLE_MAP` se llama cuando la pantalla entera está en `map_buff` (tras
`MAPPED_TILESETS`), así que los tiles anteriores a `rdi` son los definitivos y los
siguientes aún los decodificados; con los mapas empaquetados, según se van leyendo
(respeta `_gpit`, `_gp_gen` y `_rdt2`). No funciona con `UNPACKED_MAP`. Nin Nin lo usa
para las reglas de dibujo del NES.

### `custom_clear_tile ()` y `player_custom_frame_ptr ()`

`custom_clear_tile ()` pone en `_t` y `_n` el tile y el comportamiento que deja un
cerrojo abierto (sin la opción, el tile 0 con el comportamiento 0). Nin Nin deja el fondo
de la fase.

`player_custom_frame_ptr ()` sustituye la última línea de la selección de frame: el
motor ya ha elegido `player.frame`, y tú pones `player.next_frame` donde quieras (un
buffer con el frame volteado, por ejemplo). Punchy lo usa así.

### `CUSTOM_SCREENS`

Con `CUSTOM_SCREENS`, `pantallas.h` no define nada y en su lugar incluye
`dev/custom_screens.h`, que tiene que definir `title_screen ()`, `game_over ()` y
`game_ending ()` (el bucle principal las llama igual que siempre) y las pantallas que
necesiten (`s_title`, ...; `s_marco` sólo sin `DIRECT_TO_PLAY`). Sirve para títulos con
menús, escenas, contraseñas o finales que no son una pantalla fija, y para no meter en
el binario pantallas que no se usan. Lo usan Uwol, Nanako y los Ramiro.

### `CPC_CUSTOM_KEYS`

En CPC las teclas por defecto (`def_keys`, que se eligen con "1" en el título, y
`def_keys_joy`, con "2") están en `cpc.h`. Con `CPC_CUSTOM_KEYS` se toman de tu
`dev/cpc_keys.h`, con la misma forma: 12 palabras (izquierda, derecha, arriba, abajo,
botón A, botón B, AUX3, AUX4, AUX1, AUX2, ENTER, ESC), cada una con la columna y la fila
de la tecla en la matriz del teclado (la tabla está en `cpc.h`).

## Tiles hechos de cualquier carácter

Con `CHR_MAPPED_TILES` el tile *t* no son los caracteres `64+t*4` a `67+t*4`, sino
cuatro cualesquiera:

* **ZX:** `tile_map [t*8]` a `tile_map [t*8+7]` son (atributo, carácter) para
  arriba-izquierda, arriba-derecha, abajo-izquierda y abajo-derecha.
* **CPC (`CPC_DIRTY`):** `tile_map [t*4]` a `tile_map [t*4+3]` son los cuatro patrones.

Es el formato del mapa de tiles de `mkts_om` (`metatileset` en un script,
`output tmaps`), y `tile_map` es tuyo: puedes cambiarlo por nivel. El charset entero
(256 caracteres) queda para patrones: con un script de `mkts_om` puedes hacer un solo
pool con la fuente y los tilesets de todos los niveles, que comparten los patrones
repetidos. Si el charset no trae la fuente ASCII, `DIGIT_BASE` dice dónde está el `0`
del marcador, el título no escribe la versión y el game over escribe `GAME_OVER_TEXT`.

Con `TILE_ATTR_MASK` y `tile_attr_and = 0`, `tile_attr_or` a un color, la pantalla sale de
ese color (salas a oscuras, como las de Yun). Vale para lo que se pinte a partir de ese
momento; la pantalla actual hay que repintarla.

## CPC sin superbuffer (`CPC_DIRTY`)

Compilando con `-DCPC -DCPC_DIRTY` (sin `system/tilemap_conf.asm`) y enlazando con
`-lcpcdirty`, el CPC usa la librería `cpcdirty` en vez del superbuffer de cpcrslib.
`cpc_dirty.h` es el pegamento entre el motor y la librería; cómo funciona el render, la
memoria y las rutinas está en `exp/lib/cpcdirty/README.md`.

Hay tres modos:

* **Modo 1** (`-DMODE_1`): 4 tintas compartidas por tiles y sprites; el pen 0 de los
  sprites es transparente. `cd_pal_bg` son las 4 tintas. Nin Nin.
* **Modo 0 con paleta partida** (`-DMODE_0`): pen = fondo × 4 + sprite. Los patrones usan
  los bits de pen 2-3 y los sprites los 0-1, con OR y sin máscara. `cd_set_palette ()`
  pone las 16 tintas a partir de dos tablas de 16 tintas hardware (las de
  `mkts_om mode=pals`): los pens 0, 4, 8 y 12 de `cd_pal_bg` y los 1-3 de `cd_pal_spr`.
  Así, la paleta con la que conviertes los tiles da sus tintas, y lo mismo con la de los
  sprites. Con `CD_GEOMETRY` cada hueco de sprite tiene su tamaño (`cd_geom []`: alto en
  líneas y ancho en bytes por hueco, y `CD_CACHE_END`). Yun y Punchy.
* **Modo 0 de 16 colores** (`-DMODE_0` + `MODE_0_NIBBLE`): 16 tintas compartidas; el pen
  `TRANSPARENT_PEN` de los sprites es transparente, y los tiles lo pueden usar como un
  color más. `cd_pal_bg` son las 16 tintas. Sir Ababol 2.

En los modos con máscara, `BLACK_PEN` es el pen del patrón 0.

* **Área de juego:** 30x20 celdas de patrones (2 bytes x 8 líneas), siempre con
  `CHR_MAPPED_TILES`. Los patrones (`cpc/patterns.zx0`) son el pool de patrones de
  `mkts_om` en zx0. Los tiles y los sprites marcan las celdas que tocan, y el volcado
  recompone cada celda sucia (patrón + sprites) y la escribe en pantalla fila a fila,
  detrás del haz: no hay parpadeo.
* **Memoria:** los 12 KB del superbuffer (9000-BFFF) pasan a ser patrones, buffers y
  tablas; lo que queda libre por encima (`CD_FREE`) depende del modo.
* **Sprites:** `sp_sw []` como siempre (`spr_empty` = nada). Cada sprite tiene una caché
  que se rehace cuando cambia de frame o de fase. Si cambias el contenido de un frame sin
  cambiar su dirección (un buffer de volteo), pon a 0 su clave en `CD_KEY_SP`
  (`cpcdirty.h`) para que se rehaga, como hace Punchy.
* **Pantallas** (`titlec.bin`, `marcoc.bin`, `endingc.bin`, o con `_cpc` si defines
  `CPC_SCREENS_SUFFIX`): superbuffers de `mkts_om` (`mode=superbuffer`) en zx0. Se
  descomprimen en 9000, se copian a pantalla y se rehace el render (`cd_init`), que pone la
  paleta de `my_inks` (`cpc/pal.h`). Lo que tengas en 9000-BFFF se pierde, así que
  descomprime lo tuyo después (por ejemplo, en `custom_level_setup ()`).
* **Texto y marcador** fuera del área de juego: van directos a pantalla; en modo 0 con
  paleta partida, con el color 3 del patrón en la tinta 3 de sprite; en los otros dos, tal
  cual. Si conviertes la fuente con un script de `mkts_om` (`mode=scripted`), no puedes usar
  `greyordered` (sólo vale con `chars` y `strait2x2`): el texto sale con los pens con los
  que esté dibujada.

Con `CPC_SCREEN_80` se usa la pantalla normal del CPC (80 bytes x 200 líneas, sin tocar
el CRTC) en lugar de la de MK1 (64 x 192). Esa pantalla no deja huecos de 512 bytes al
final de cada bloque de 2K, así que los buffers que MK1 pone ahí (`BASE_ROOM_BUFFERS`,
`BASE_ARRAYS`, `BASE_WYZ`, `BASE_SPRITES`, `BASE_CUSTOM`) van encima de los de la
librería (`CD_FREE`), y la pila baja a C000. Las pantallas son pantallas normales de 16K
(`mkts_om mode=scr`) en zx0, que se descomprimen directamente en C000.

## Herramientas

Las de `src/utils`, que son las mismas en `exp/src/utils` y en los `utils/` de los
juegos. Las que tienen opciones para el exp (sin ellas hacen lo de siempre):

| Herramienta | Opciones |
|---|---|
| `mapcnv` | `bin` escribe el mapa y los cerrojos en crudo (4 bytes cada uno: pantalla, x, y, 0), para descomprimirlos encima de los arrays; `maxlocks=n` rellena los cerrojos hasta `n` (pantalla 255); `screens=n` rellena el mapa hasta `n` pantallas. |
| `ene2h` | `bin=fichero.bin` escribe además `malotes` y `hotspots` en crudo, en el mismo orden que el `.h`; `screens=n` los rellena hasta `n` pantallas. |
| `rle44map_sp` | `keepempty` codifica también las pantallas vacías (antes no tenían datos y su índice era 0, que el motor leía mal); `maxlocks=n`. Los tres `rle*map_sp` admiten ya más de 16 cerrojos. |
| `sprcnv2` | `nomask bin` escribe los bloques en crudo, para sets que se descomprimen en tiempo de ejecución; `tall`, celdas de 16x24 (`PLAYER_TALL`); `from=k`, empezar en la celda `k`; `label=nombre`, etiquetas `nombre_N_a/b/c`. |
| `ts2bin` | `pureblack47`: el tile 47 todo a 0. |
| `cpctape` | Añade un fichero a una cinta `.cdt` (abajo). |
| `cpcdsk` | Hace un disco `.dsk` (abajo). |

Si una de estas herramientas es de antes, ignora la opción sin avisar. Las fuentes están
junto a los `.exe`: `src/utils/build_tools.bat` las recompila (necesita `fbc` en el
`PATH`) y `exp/upd_utils.bat` copia las herramientas de `src/utils` a `exp/src/utils` y a
los `utils/` de los juegos de `exp/`.

### Cintas y discos de CPC: `cpctape` y `cpcdsk`

* `cpctape in=fichero out=juego.cdt mode=fw|raw [new] [name=NOMBRE] [load=..] [exec=..]
  [rl=740] [pause=2000]` añade un fichero a una cinta (la crea con `new` o si no existe).
  `mode=fw` es un fichero normal del firmware (lo que carga `RUN""`: bloques de 2K, 1000
  baudios); `mode=raw` es un bloque para `cpct_miniload` (el cargador de
  `system/loadercpc.asm`: tono, sincronía, 2 pulsos por bit de `rl` o `2 * rl` estados, y
  un byte de comprobación al final que no cuenta en el tamaño que se le pide al cargador).
* `cpcdsk out=juego.dsk file1=juego.bin,JUEGO.BIN,0x400,0x400 [file2=...]` hace un disco
  DATA (40 pistas, 9 sectores) con ficheros binarios con cabecera de AMSDOS (fichero
  local, nombre en el disco, dirección de carga y de ejecución): `RUN"JUEGO`.

La cinta típica: el preloader (`fw`, se carga en 0400 con `RUN""`) carga el cargador
(`raw`) en BA00, y éste el juego comprimido (`raw`) por debajo de BA00 y lo descomprime en
0400. Sir Ababol 2 lo hace así.

## Cómo portar un juego

1. Copia `exp/src` entero con el nombre del juego (o parte del juego de `exp/` que más se
   le parezca y quítale lo suyo).
2. Decide la forma del motor del jugador: el de MK1 con sus parámetros, el de MK1 con
   `custom_pre_move ()` o `PLAYER_CUSTOM_VENG` / `HENG` para lo que no encaje, o
   `PLAYER_CUSTOM_MOVE` para escribirlo entero (los Ramiro, Sir Ababol 2).
3. Si el original tiene varios niveles, `ENABLE_CUSTOM_LEVELS`: cada nivel se convierte
   con `bin` / `screens=n` y se descomprime en `custom_level_setup ()`. Si no caben todos,
   varias cargas: una macro en la línea de compilación (`-DYUN_LOAD=n`, `-DNN_LOAD=n`,
   `-DSA2_LOAD=n`) y un bloque por carga en los scripts de compilación. Lo que dependa de la carga
   tiene que llevar su número en el nombre, o guardarse aparte por carga, para que
   `justcompile` de una carga no use lo de la otra.
4. Los gráficos con `mkts_om` en modo script: un pool de patrones y un `tile_map` por
   nivel (`CHR_MAPPED_TILES`). En CPC, elige el modo de `CPC_DIRTY` por los colores del
   original.
5. Sprites que no son de 16x16: `PLAYER_TALL`, `BIG_SPRITES`, `CD_GEOMETRY`; frames
   volteados o calculados, con `PLAYER_CUSTOM_FRAME_PTR`. Sprites que no son el jugador ni
   enemigos (proyectiles, piezas), con `ENABLE_CUSTOM_SPRITES`.
6. El resto, en `custom.h` y en archivos tuyos. Si te hace falta cambiar un archivo de
   motor, márcalo (`<JUEGO> ONLY` ... `<JUEGO> ONLY END`), apúntalo en el README y
   comprueba con `exp/check_engine.py`. Si el cambio le serviría a otro juego, lo suyo es
   que pase al exp como opción o hook.
