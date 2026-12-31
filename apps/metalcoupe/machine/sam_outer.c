/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Copyright (c) 2026 David Crespo Tascón */
/*
 * METALCOUPE's outer screen (emu_outer.h). Its decoration: the SAM Coupé logo's blue, red and white.
 *
 */
#include "emu_outer.h"
#include "../version.h"

static const char *const s_Exts[] = {".dsk", ".mgt", ".sad", ".sbt", 0};

static const emu_control_t s_Keyboard[] = {
	{"The keys", "the SAM's, by position"}, {"F1 to F10", "F1 to F9, F0"}, {"Left Ctrl", "SYMBOL"},
	{"Right Ctrl, Alt", "CNTRL"}, {"AltGr, `", "EDIT"}, {"Backspace", "DELETE"}, {"Insert, \\", "INV"},
	{"F11", "the OSD"}, {"F12", "this menu"}, {"F12 held 2 s", "the launcher"}, {0, 0}};
static const emu_control_t s_Pads[] = {
	{"D-pad, left stick", "joystick"}, {"South, West", "fire"}, {"First pad", "joystick 1 (6 to 0)"},
	{"Second pad", "joystick 2 (1 to 5)"},
	{"USB mouse", "the SAM mouse"}, {"Home", "this menu"}, {"Select + Start held", "the launcher"}, {0, 0}};
static const emu_controls_page_t s_Controls[] = {{"KEYBOARD", s_Keyboard}, {"PADS", s_Pads}};

const emu_outer_t sam_outer = {
	"METALCOUPE",
	{RMLOOK_DECO_VERTICAL, 3, {RMLOOK_RGB (0x02, 0x68, 0xFB), RMLOOK_RGB (0xE9, 0x2C, 0x52), RMLOOK_RGB (0xFF, 0xFF, 0xFF)}},
	1, {{"GAMES", s_Exts, "SAMCOUPE", "No disks here."}},
	{"The SAM Coup\xE9 for the Raspberry Pi",
	 "Built on Circle (Rene Stange) and circle-stdlib (Stephan M\xFChlstrasser); SimCoupe (Simon Owen, Allan Skillman, "
	 "Dave Laundon), with Dave Hooper's SAASound, Ivan Kosarev's Z80, Dag Lem's reSID and Shay Green's Blip Buffer.",
	 "Put your games in the SAMCOUPE/ folder. ROM 3.0 by Dr Andy Wright; SAMDOS 2 by Miles Gordon Technology.", 0},
	2, s_Controls,
	"MetalCoupe", METALCOUPE_VERSION};
