// SPDX-License-Identifier: GPL-2.0-or-later
// RaspMetal: a stand-in for SimCoupe's header of this name (third_party/simcoupe 1.2.17, Simon Owen and others), with
// no Blue Alpha VoiceBox: its SP0256-AL2 speech data is Microchip's, not ours to give out.
#pragma once
#include "Sound.h"
class VoiceBoxDevice final : public SoundDevice {};
extern std::unique_ptr<VoiceBoxDevice> pVoiceBox;
