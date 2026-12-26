// SPDX-License-Identifier: GPL-2.0-or-later
// RaspMetal: a stand-in for SimCoupe's header of this name (third_party/simcoupe 1.2.17, Simon Owen and others), with
// no GUI of its own (emu_platform's menus instead).
#pragma once
#include "FrameBuffer.h"
namespace GUI
{
inline bool IsActive () { return false; }
inline bool IsModal () { return false; }
inline void Draw (FrameBuffer &) {}
inline void Stop () {}
}
