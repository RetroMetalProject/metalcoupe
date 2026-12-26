// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 David Crespo Tascón
// The SAM Coupé's ROM 3.0 in the kernel (roms/samcoupe.rom, as SimCoupe gives it out: roms/README.md)
	.section .rodata
	.global	sam_rom, sam_rom_end
	.balign	16
sam_rom:
	.incbin	"roms/samcoupe.rom"
sam_rom_end:
	.byte	0
// SAMDOS 2, for the disks without a DOS (roms/samdos2.sbt)
	.global	sam_dos, sam_dos_end
	.balign	16
sam_dos:
	.incbin	"roms/samdos2.sbt"
sam_dos_end:
	.byte	0
#ifndef __aarch64__
	.section .note.GNU-stack,"",@progbits
#endif
