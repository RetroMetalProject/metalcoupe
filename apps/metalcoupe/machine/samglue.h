// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 David Crespo Tascón
// Between the SAM Coupé (sam.cpp) and what runs it: the kernel (samlog.cpp) or the PC (host/samrun.cpp)
#ifndef RASPMETAL_SAMGLUE_H
#define RASPMETAL_SAMGLUE_H

#ifdef __cplusplus
extern "C" {
#endif
void sam_log (const char *format, ...);		// to the kernel's log, source "sam"
unsigned sam_micros (void);			// a microsecond clock
extern const char *sam_root;			// the card's root: "" on the Pi, a folder on the PC
extern const unsigned char sam_rom[], sam_rom_end[];	// sam_rom.S: ROM 3.0
extern const unsigned char sam_dos[], sam_dos_end[];	// and SAMDOS 2
#ifdef __cplusplus
}
#endif
#endif
