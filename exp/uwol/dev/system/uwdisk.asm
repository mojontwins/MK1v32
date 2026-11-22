; Uwol (CPC) - disk: RUN"UWOL runs this, at 8000. With the firmware: mode 0,
; the loading palette, UWOL.SCR (the loading screen) to C000 and UWOLGAME.BIN
; (the game) to 0400, which is run.

	org $8000

	defc SCR_SET_MODE = $BC0E
	defc SCR_SET_INK = $BC32
	defc SCR_SET_BORDER = $BC38
	defc CAS_IN_OPEN = $BC77
	defc CAS_IN_CLOSE = $BC7A
	defc CAS_IN_DIRECT = $BC83

	defc BUFFER = $8800 			; AMSDOS needs 2K

	xor  a
	call SCR_SET_MODE
	ld   bc, 0
	call SCR_SET_BORDER

	; The loading palette, so the screen shows while it loads
	ld   hl, loadpal_fw
	xor  a
.ink_loop
	push af
	push hl
	ld   b, (hl)
	ld   c, b
	call SCR_SET_INK
	pop  hl
	pop  af
	inc  hl
	inc  a
	cp   16
	jr   nz, ink_loop

	ld   hl, fn_scr
	ld   b, 8
	ld   de, $C000
	call load_file

	ld   hl, fn_game
	ld   b, 12
	ld   de, $0400
	call load_file

	jp   $0400

	; HL: file name, B: its length, DE: where to
.load_file
	push de
	ld   de, BUFFER
	call CAS_IN_OPEN
	pop  hl
	jr   nc, load_fail
	call CAS_IN_DIRECT
	jr   nc, load_fail
	jp   CAS_IN_CLOSE
.load_fail
	rst  0 					; reset

.fn_scr
	defm "UWOL.SCR"
.fn_game
	defm "UWOLGAME.BIN"

	INCLUDE "loadpal.inc"
