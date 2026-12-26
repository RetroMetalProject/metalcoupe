// SPDX-License-Identifier: GPL-2.0-or-later
// RaspMetal: a stand-in for SimCoupe's header of this name (third_party/simcoupe 1.2.17, Simon Owen and others), with
// the resources' paths (sam.cpp).
#pragma once
class OSD
{
public:
	static std::string MakeFilePath (PathType type, const std::string &filename = "");
	static void DebugTrace (const std::string &) {}
};
