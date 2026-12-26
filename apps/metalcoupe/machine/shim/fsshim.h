// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 David Crespo Tascón
// RaspMetal: the few std::filesystem calls SimCoupe's core makes, over stdio (FatFs under newlib on the Pi)
#pragma once
#include <cstdio>
#include <string>
#include <system_error>

namespace fs
{
struct path
{
	std::string s;
	path (const std::string &r) : s (r) {}
	path (const char *p) : s (p) {}
	std::string string () const { return s; }
	path filename () const { const auto n = s.find_last_of ('/'); return n == std::string::npos ? s : s.substr (n + 1); }
	path extension () const
	{
		const std::string f = filename ().s;
		const auto n = f.find_last_of ('.');
		return n == std::string::npos || n == 0 ? std::string () : f.substr (n);
	}
	path operator/ (const std::string &r) const { return s.empty () ? r : s + "/" + r; }
};
using file_time_type = long;
inline file_time_type last_write_time (const path &, std::error_code &) { return 0; }
inline bool exists (const path &r) { FILE *f = fopen (r.s.c_str (), "rb"); if (f) fclose (f); return f != nullptr; }
inline long file_size (const path &r, std::error_code &rError)
{
	FILE *f = fopen (r.s.c_str (), "rb");
	long n = -1;
	if (f != nullptr)
	{
		if (fseek (f, 0, SEEK_END) == 0) n = ftell (f);
		fclose (f);
	}
	if (n < 0) rError = std::make_error_code (std::errc::no_such_file_or_directory);
	return n;
}
}
