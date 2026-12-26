// SPDX-License-Identifier: GPL-2.0-or-later
// RaspMetal: a stand-in for SimCoupe's header of this name (third_party/simcoupe 1.2.17, Simon Owen and others), with
// no hard disk interfaces: nothing attached, nothing on the bus.
#pragma once
#include "SAMIO.h"
class AtaAdapter : public IoDevice
{
public:
	bool Attach (const std::string &, int) { return true; }
	void Detach () {}
	bool IsActive () const { return false; }
};
class AtomDevice final : public AtaAdapter {};
class AtomLiteDevice final : public AtaAdapter {};
class SDIDEDevice final : public AtaAdapter {};
extern std::unique_ptr<AtaAdapter> pAtom, pAtomLiteLeft, pAtomLite, pSDIDE;
