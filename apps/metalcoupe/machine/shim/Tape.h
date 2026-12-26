// SPDX-License-Identifier: GPL-2.0-or-later
// RaspMetal: a stand-in for SimCoupe's header of this name (third_party/simcoupe 1.2.17, Simon Owen and others), with
// no tapes (SimCoupe's need libspectrum).
#pragma once
namespace Tape
{
inline bool IsPlaying () { return false; }
inline std::string GetPath () { return {}; }
inline bool Insert (const std::string &) { return true; }
inline void Eject () {}
inline void Stop () {}
inline void NextEdge (uint32_t) {}
inline void EiHook () {}
inline bool RetZHook () { return false; }
inline void InFEHook () {}
}
