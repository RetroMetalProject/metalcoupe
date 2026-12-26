// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 David Crespo Tascón
// RaspMetal: SAASound's configuration as its CMake writes it by default, but for its config file (off)
#pragma once
#define EXTERNAL_CLK_HZ 8000000
#define SAMPLE_RATE_HZ 44100
#ifndef DEFAULT_OVERSAMPLE
#define DEFAULT_OVERSAMPLE 3	// upstream 6 (64x): 8x is within 1.2 dB of its aliasing and four times cheaper a frame
#endif
#define DEFAULT_UNBOOSTED_MULTIPLIER 11.3
#define DEFAULT_BOOST 1
