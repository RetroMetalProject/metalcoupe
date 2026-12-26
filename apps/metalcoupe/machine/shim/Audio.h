// SPDX-License-Identifier: GPL-2.0-or-later
// RaspMetal: a stand-in for SimCoupe's header of this name (third_party/simcoupe 1.2.17, Simon Owen and others), with
// the frame's samples handed to the glue (sam.cpp); the return is SimCoupe's buffer level, unused.
#pragma once
namespace Audio
{
inline bool Init () { return true; }
inline void Exit () {}
float AddData (uint8_t *data, int len_bytes);
}
