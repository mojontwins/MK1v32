# Trabajo Basura

Juego de ejemplo de MK1 v3.2 vanilla, para ZX Spectrum y Amstrad CPC (modo 0). Se compila con `dev/comp.bat`; la máquina se elige con `set om=` dentro del script (`cpc` o `zx`).

# Motor

Trabajo Basura usa el motor vanilla (`src`): sus archivos de motor son una copia exacta de los de `src/dev` (`src/engine_files.txt`), salvo los bloques marcados `TB ONLY` (`python3 exp/check_engine.py --engine src games/tb` lo comprueba). `custom.h`, `extern.h` y `cpc/extrasprites.h`/`speccy/extrasprites.h` son las plantillas de `src` (el juego no tiene código propio).

Bloques marcados:

| Archivo | Qué hace |
| --- | --- |
| `pantallas.h` (1 línea) | El texto de versión del título va en la fila 15, debajo del logo |
| `system/loadercpc.asm-orig` (1 línea) | Los colores del cargador de CPC (`COLORES_CARGA equ $445f`) |
