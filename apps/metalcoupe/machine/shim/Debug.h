// SPDX-License-Identifier: GPL-2.0-or-later
// RaspMetal: a stand-in for SimCoupe's header of this name (third_party/simcoupe 1.2.17, Simon Owen and others), with
// no debugger.
#pragma once
#include "FrameBuffer.h"
namespace Breakpoint
{
inline constexpr std::array<int, 0> breakpoints {};
inline std::optional<int> Hit () { return std::nullopt; }
inline void RemoveAll () {}
}
namespace Debug
{
inline bool Start (std::optional<int> = std::nullopt) { return false; }
inline void FrameEnd () {}
inline void Refresh () {}
inline void OnRet () {}
inline void RetZHook () {}
inline bool IsActive () { return false; }
inline void AddTraceRecord () {}
}
