// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright (c) 2026 David Crespo Tascón; the frame's loop after SimCoupe's CPU::Run, (c) Simon Owen and others
/*
 * The SAM Coupé for components/emu_platform: SimCoupe 1.2.17's core (third_party/simcoupe) behind an emu_machine_t, its
 * desktop half replaced by the headers in shim/.
 *
 * SimCoupe runs a frame and returns, so frame() calls it straight. Its picture is 8-bit, 16 pixels a cell (the SAM's
 * 512-wide mode 3 needs them; the others double them), 40 cells by 288 lines with the borders: a half-pixel frame of
 * 640 x 288 for the platform. Its sound, 44.1 kHz stereo, a frame at a time.
 * A disk is attached and BOOT typed at the start-up screen, as SimCoupe's own auto-boot. The start-up memory test and
 * the disk run fast: as many of the SAM's frames in one of ours as fit.
 */
#include "SimCoupe.h"

#include "Audio.h"
#include "CPU.h"
#include "Drive.h"
#include "Events.h"
#include "Frame.h"
#include "Input.h"
#include "Joystick.h"
#include "Keyboard.h"
#include "Keyin.h"
#include "Mouse.h"
#include "Options.h"
#include "Sound.h"
#include "UI.h"
#include "Video.h"

#include "emu_platform.h"
#include "emu_outer.h"
#include "samglue.h"

extern "C" const emu_outer_t sam_outer;		// sam_outer.c

#define SAM_W		640			// half pixels: 40 cells of 16
#define SAM_H		288
#define SAM_PITCH	(SAM_W * 4)

namespace Options { Config g_config; }
namespace Keyboard { std::array<uint8_t, 9> key_matrix; }

static bool s_loaded;
static unsigned s_frames, s_fast_frames, s_frame_us, s_frame_max_us;

/* ---------------------------------------------------------------- SimCoupe's host half (shim/) */

std::string OSD::MakeFilePath (PathType type, const std::string &filename)
{
	// SAMDOS: for the disks without a DOS of their own
	if (type == PathType::Resource && (filename == "samcoupe.rom" || filename == "samdos2.sbt")) return "builtin:" + filename;
	return {};
}

std::optional<std::vector<uint8_t>> BuiltinFile (const std::string &path)
{
	if (path == "builtin:samcoupe.rom") return std::vector<uint8_t> (sam_rom, sam_rom_end);
	if (path == "builtin:samdos2.sbt") return std::vector<uint8_t> (sam_dos, sam_dos_end);
	return std::nullopt;
}

void UI::ShowMessage (MsgType, const std::string &message)
{
	sam_log ("%s", message.c_str ());
}

void Input::Purge ()			// while a disk loads fast: no keys
{
	Keyboard::key_matrix.fill (0xff);
}

static uint32_t s_rgb[NUM_PALETTE_COLOURS];

void Video::Update (const FrameBuffer &fb)
{
	if (!emu_frame_shown ()) return;
	uint8_t *out = emu_framebuffer ();
	for (int y = 0; y < SAM_H; y++)
	{
		const uint8_t *in = fb.GetLine (y);
		uint32_t *row = reinterpret_cast<uint32_t *> (out + y * SAM_PITCH);
		for (int x = 0; x < SAM_W; x++) row[x] = s_rgb[in[x] & (NUM_PALETTE_COLOURS - 1)];
	}
}

#define SND_MAX 2048				// stereo frames: a SAM frame's 881 with room
static int16_t s_snd[2 * SND_MAX];
static int s_snd_n;

float Audio::AddData (uint8_t *data, int len_bytes)
{
	const int n = std::min (len_bytes / BYTES_PER_SAMPLE, SND_MAX - s_snd_n);
	memcpy (s_snd + 2 * s_snd_n, data, n * BYTES_PER_SAMPLE);
	s_snd_n += n;
	return 0.5f;
}

/* ---------------------------------------------------------------- the keyboard: the SAM's matrix, by position */

enum : uint8_t
{
	K_SHIFT, K_Z, K_X, K_C, K_V, K_F1, K_F2, K_F3,
	K_A, K_S, K_D, K_F, K_G, K_F4, K_F5, K_F6,
	K_Q, K_W, K_E, K_R, K_T, K_F7, K_F8, K_F9,
	K_1, K_2, K_3, K_4, K_5, K_ESC, K_TAB, K_CAPS,
	K_0, K_9, K_8, K_7, K_6, K_MINUS, K_PLUS, K_DELETE,
	K_P, K_O, K_I, K_U, K_Y, K_EQUALS, K_QUOTES, K_F0,
	K_RETURN, K_L, K_K, K_J, K_H, K_SEMICOLON, K_COLON, K_EDIT,
	K_SPACE, K_SYMBOL, K_M, K_N, K_B, K_COMMA, K_PERIOD, K_INV,
	K_CNTRL, K_UP, K_DOWN, K_LEFT, K_RIGHT, K_NONE
};

static const struct { uint8_t usage, key; } KEYS[] = {
	{0x04, K_A}, {0x05, K_B}, {0x06, K_C}, {0x07, K_D}, {0x08, K_E}, {0x09, K_F}, {0x0A, K_G}, {0x0B, K_H}, {0x0C, K_I},
	{0x0D, K_J}, {0x0E, K_K}, {0x0F, K_L}, {0x10, K_M}, {0x11, K_N}, {0x12, K_O}, {0x13, K_P}, {0x14, K_Q}, {0x15, K_R},
	{0x16, K_S}, {0x17, K_T}, {0x18, K_U}, {0x19, K_V}, {0x1A, K_W}, {0x1B, K_X}, {0x1C, K_Y}, {0x1D, K_Z},
	{0x1E, K_1}, {0x1F, K_2}, {0x20, K_3}, {0x21, K_4}, {0x22, K_5}, {0x23, K_6}, {0x24, K_7}, {0x25, K_8}, {0x26, K_9}, {0x27, K_0},
	{0x28, K_RETURN}, {0x29, K_ESC}, {0x2A, K_DELETE}, {0x2B, K_TAB}, {0x2C, K_SPACE},
	{0x2D, K_MINUS}, {0x2E, K_PLUS},	// right of 0: - and + ( / and * shifted)
	{0x2F, K_EQUALS}, {0x30, K_QUOTES},	// right of P: = and "
	{0x33, K_SEMICOLON}, {0x34, K_COLON},	// right of L: ; and :
	{0x31, K_INV}, {0x32, K_INV}, {0x64, K_INV}, {0x49, K_INV},
	{0x36, K_COMMA}, {0x37, K_PERIOD}, {0x35, K_EDIT}, {0x65, K_EDIT}, {0x39, K_CAPS},
	{0x3A, K_F1}, {0x3B, K_F2}, {0x3C, K_F3}, {0x3D, K_F4}, {0x3E, K_F5}, {0x3F, K_F6}, {0x40, K_F7}, {0x41, K_F8}, {0x42, K_F9}, {0x43, K_F0},
	{0x59, K_F1}, {0x5A, K_F2}, {0x5B, K_F3}, {0x5C, K_F4}, {0x5D, K_F5}, {0x5E, K_F6}, {0x5F, K_F7}, {0x60, K_F8}, {0x61, K_F9}, {0x62, K_F0},
	{0x58, K_RETURN},
	{0x4F, K_RIGHT}, {0x50, K_LEFT}, {0x51, K_DOWN}, {0x52, K_UP},
	{0xE1, K_SHIFT}, {0xE5, K_SHIFT}, {0xE0, K_SYMBOL}, {0xE4, K_CNTRL}, {0xE2, K_CNTRL}, {0xE6, K_EDIT},
};

static void read_input (const uint8_t pads[EMU_PADS])
{
	uint8_t held[32], pressed[32];
	emu_key_usages (held, pressed);
	auto &m = Keyboard::key_matrix;
	m.fill (0xff);
	for (const auto &k : KEYS)
		if (held[k.usage >> 3] & (1u << (k.usage & 7))) m[k.key >> 3] &= ~(1u << (k.key & 7));
	if (Keyin::IsTyping ()) m.fill (0xff);

	for (int i = 0; i < 2; i++)
	{
		const uint8_t p = pads[i];
		Joystick::SetPosition (i, (p & EMU_PAD_LEFT ? HJ_LEFT : 0) | (p & EMU_PAD_RIGHT ? HJ_RIGHT : 0) |
					  (p & EMU_PAD_UP ? HJ_UP : 0) | (p & EMU_PAD_DOWN ? HJ_DOWN : 0));
		Joystick::SetButtons (i, p & (EMU_PAD_A | EMU_PAD_B) ? 1 : 0);
	}
	m[4] &= ~Joystick::ReadSinclair2 (0);		// joystick 1: the keys 6 to 0
	m[3] &= ~Joystick::ReadSinclair1 (1);		// joystick 2: 1 to 5

	int dx, dy, wheel;
	unsigned buttons;
	if (emu_mouse (&dx, &dy, &wheel, &buttons))
	{
		pMouse->MoveNative (dx, -dy);
		pMouse->SetButton (1, buttons & 1);
		pMouse->SetButton (2, buttons & 4);	// SimCoupe's order (SDL's): 2 the middle one
		pMouse->SetButton (3, buttons & 2);
	}
}

/* ---------------------------------------------------------------- the machine */

static void run_frame (void)			// SimCoupe's CPU::Run, one of the SAM's frames
{
	for (;;)
	{
		CPU::ExecuteChunk ();
		Frame::End ();
		if (CPU::frame_cycles < CPU_CYCLES_PER_FRAME) continue;	// the frame interrupt that starts the first one
		EventFrameEnd (CPU_CYCLES_PER_FRAME);
		IO::FrameUpdate ();
		Frame::Flyback ();
		CPU::frame_cycles %= CPU_CYCLES_PER_FRAME;
		s_frames++;
		return;
	}
}

static void frame (const uint8_t pads[EMU_PADS])
{
	s_snd_n = 0;
	if (!s_loaded)
	{
		memset (emu_framebuffer (), 0, SAM_PITCH * SAM_H);
		return;
	}
	read_input (pads);
	const unsigned t0 = sam_micros ();
	run_frame ();
	s_frame_us = sam_micros () - t0;
	s_frame_max_us = std::max (s_frame_max_us, s_frame_us);
	while (Frame::TurboMode () && sam_micros () - t0 + s_frame_us < 15000)
	{
		run_frame ();
		s_fast_frames++;
	}
}

static esp_err_t load (const char *, uint8_t *, size_t)
{
	return ESP_ERR_NOT_SUPPORTED;		// every disk by its path (load_path)
}

static void start (void)			// power on: memory, chips, the disk's BOOT queued
{
	g_nTurbo = 0;
	CPU::frame_cycles = 0;
	Frame::Init ();
	CPU::Init (true);
	IO::QueueAutoBoot (AutoLoadType::Disk);
}

static esp_err_t load_path (const char *name, const char *path, const char *)
{
	auto &o = Options::g_config;
	o = Config {};
	o.visiblearea = 3;			// the whole of the TV's active picture
	o.drivelights = 0;
	o.profile = o.status = false;
	o.voicebox = false;
	o.disk1 = std::string (sam_root) + (path[0] == '/' ? "" : "/") + path;

	const auto colours = IO::Palette ();
	for (size_t i = 0; i < colours.size (); i++)
		s_rgb[i] = 0xFF000000u | (uint32_t) colours[i].red << 16 | (uint32_t) colours[i].green << 8 | colours[i].blue;

	Sound::Init ();				// its mixing buffer
	Joystick::Init (true);
	start ();
	if (!pFloppy1 || !pFloppy1->HasDisk ())
	{
		sam_log ("not a SAM disk: %s", o.disk1.c_str ());
		IO::Exit (false);
		return ESP_FAIL;
	}
	sam_log ("disk %s (%s)", o.disk1.c_str (), name);
	s_loaded = true;
	s_frames = s_fast_frames = s_frame_max_us = 0;
	return ESP_OK;
}

static void unload (void)
{
	if (s_loaded) IO::Exit (false);		// the disk written back if the SAM changed it
	s_loaded = false;
}

static void reset (void)			// the SAM's reset button, and the disk booted again
{
	if (!s_loaded) return;
	CPU::Reset (true);
	CPU::Reset (false);
	IO::QueueAutoBoot (AutoLoadType::Disk);
}

static void button (int which)
{
	if (s_loaded && which == EMU_BUTTON_NMI) CPU::NMI ();
}

static void sam_stat (char *out, size_t n)
{
	snprintf (out, n, "frames=%u fast=%u sam_us=%u sam_max_us=%u mode=%d pc=%04x", s_frames, s_fast_frames, s_frame_us,
		  s_frame_max_us, IO::ScreenMode (), (unsigned) cpu.get_pc ());
}

static const char *const EXTS[] = {".dsk", ".mgt", ".sad", ".sbt", nullptr};

static emu_machine_t machine (void)
{
	emu_machine_t m {};
	m.id = "metalcoupe";
	m.title = "SAM COUPE";
	m.dir = "SAMCOUPE";
	m.exts = EXTS;
	m.ui = &emu_outer_ui;
	m.outer = &sam_outer;
	m.pitch = SAM_PITCH;
	m.rgb32 = true;
	m.half_pixels = true;
	m.palettes = 1;
	m.palette_label = [] (int) -> const char * { return "SAM"; };
	m.color_rgb = [] (uint8_t, int) -> uint32_t { return 0; };	// the platform fills its byte table at each load; rgb32: not used
	m.load = load;
	m.load_path = load_path;
	m.unload = unload;
	m.pal = [] { return true; };
	m.mapper = [] { return -1; };
	m.frame = frame;
	m.samples = [] (int *n) -> const int16_t * { *n = 0; return nullptr; };
	m.samples_stereo = [] (int *n) -> const int16_t * { *n = s_snd_n; return s_snd; };
	m.reset = reset;
	m.screen_width = [] { return SAM_W; };
	m.screen_height = SAM_H;
	// a 6 MHz pixel on a PAL TV (square: 7.375 MHz): SimCoupe's 59:48 (SAM.h, GFX_DISPLAY_ASPECT_RATIO)
	m.pixel_shape = [] (int, int *num, int *den) { *num = 59; *den = 48; };
	m.keyboard_own = true;			// the SAM's own keyboard
	m.esc_own = true;			// Esc is the SAM's; F12 (or a pad's Home) the menu
	m.fkeys_own = true;			// F1 to F10 are the SAM's F1 to F9 and F0
	m.f11_osd = true;			// F11 the OSD, as in the other machines
	m.menu_caps = [] { return (int) EMU_CAP_NMI; };	// no states: SimCoupe has none
	m.state_save = m.state_load = [] (const char *) { return -1; };	// asked for over the link
	m.button = button;
	m.stat = sam_stat;
	m.crop_rows = 240;
	return m;
}

extern "C" const emu_machine_t SAM_MACHINE = machine ();
