// SPDX-License-Identifier: GPL-2.0-or-later
// RaspMetal: a stand-in for SimCoupe's header of this name (third_party/simcoupe 1.2.17, Simon Owen and others), with
// what the core uses of it: no OpenGL, SDL, zlib, libspectrum, fmt or std::filesystem.
#pragma once
#include "config.h"

#include <algorithm>
#include <array>
#include <cassert>
#include <cctype>
#include <cerrno>
#include <chrono>
#include <climits>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <memory>
#include <numeric>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <sstream>
#include <tuple>
#include <vector>

#include "fmt/format.h"
#include "fsshim.h"
#include "z80.h"

#include "Util.h"
#include "OSD.h"
#include "SAM.h"
