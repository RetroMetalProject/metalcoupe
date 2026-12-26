// SPDX-License-Identifier: GPL-2.0-or-later
// RaspMetal: a stand-in for SimCoupe's header of this name (third_party/simcoupe 1.2.17, Simon Owen and others), with
// the 8-bit picture (SAM colours, 0 to 127) and none of the drawing.
#pragma once
enum : uint8_t { BLACK = 0, GREY_1 = 0, GREY_2 = 8, GREY_3 = 7, GREY_4 = 15, GREY_5 = 112, GREY_6 = 120, GREY_7 = 119, GREY_8 = 127, WHITE = 127,
		 GREEN_5 = 68, RED_6 = 42 };
struct Font { int height = 0; };
inline std::shared_ptr<Font> sPropFont;
class FrameBuffer
{
public:
	FrameBuffer (int width, int height) : m_width (width), m_height (height), m_data (width * height) {}
	const uint8_t *GetLine (int line) const { return &m_data[line * m_width]; }
	uint8_t *GetLine (int line) { return &m_data[line * m_width]; }
	int Width () const { return m_width; }
	int Height () const { return m_height; }
	void FillRect (int, int, int, int, uint8_t) {}
	void SetFont (const std::shared_ptr<Font> &) {}
	int StringWidth (const std::string &) const { return 0; }
	void DrawString (int, int, uint8_t, const std::string &) {}
private:
	int m_width, m_height;
	std::vector<uint8_t> m_data;
};
