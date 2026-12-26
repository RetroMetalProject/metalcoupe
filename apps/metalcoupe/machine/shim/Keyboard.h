// SPDX-License-Identifier: GPL-2.0-or-later
// RaspMetal: a stand-in for SimCoupe's header of this name (third_party/simcoupe 1.2.17, Simon Owen and others), with
// the SAM's key matrix as the glue sets it from the USB keyboard and the pads (sam.cpp).
#pragma once
#include "SAMIO.h"
namespace Keyboard { extern std::array<uint8_t, 9> key_matrix; }
