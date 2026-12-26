// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 David Crespo Tascón
// samglue.h's log and clock, from Circle
#include <circle/logger.h>
#include <circle/timer.h>
#include <stdarg.h>
#include "samglue.h"

const char *sam_root = "";

void sam_log (const char *pFormat, ...)
{
	va_list Args;
	va_start (Args, pFormat);
	CLogger::Get ()->WriteV ("sam", LogNotice, pFormat, Args);
	va_end (Args);
}

unsigned sam_micros (void)
{
	return CTimer::GetClockTicks ();
}
