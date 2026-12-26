// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 David Crespo Tascón
// metalcoupe: the SAM Coupé on components/emu_platform (machine/sam.cpp), SimCoupe's core
#include <circle/startup.h>

#include "emu_platform.h"

extern "C" const emu_machine_t SAM_MACHINE;

int main (void)
{
	if (emu_platform_run (&SAM_MACHINE) == 1)
	{
		reboot ();
		return EXIT_REBOOT;
	}
	halt ();
	return EXIT_HALT;
}
