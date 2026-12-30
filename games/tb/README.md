# Trabajo Basura

Juego de ejemplo de MK1 v3.2 vanilla, para ZX Spectrum y Amstrad CPC (modo 0). Se compila con `dev/comp.bat [zx|cpc] [justcompile] [noclean]` en Windows y `dev/comp.sh`, igual, en Linux (`cpc` si no se dice la máquina).

# Motor

Trabajo Basura usa el motor vanilla (`src`): sus archivos de motor son una copia exacta de los de `src/dev` (`src/engine_files.txt`), sin bloques propios (`python3 exp/check_engine.py --engine src games/tb` lo comprueba). `custom.h`, `extern.h` y `cpc/extrasprites.h`/`speccy/extrasprites.h` son las plantillas de `src` (el juego no tiene código propio).

Lo suyo:

| Dónde | Qué |
| --- | --- |
| `config.h`: `TITLE_VERSION_Y 15` | El texto de versión del título va en la fila 15, debajo del logo |
| `comp.bat`/`comp.sh`: `pasmo --equ COLORES_CARGA=445Fh` | Los colores del borde mientras carga en CPC |
