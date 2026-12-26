// SPDX-License-Identifier: GPL-2.0-or-later
// RaspMetal: a stand-in for SimCoupe's header of this name (third_party/simcoupe 1.2.17, Simon Owen and others), with
// what the core uses of it: nothing to poll, the messages to the log (sam.cpp).
#pragma once
#include "Video.h"
namespace UI
{
inline bool CheckEvents () { return true; }
void ShowMessage (MsgType type, const std::string &message);
}
