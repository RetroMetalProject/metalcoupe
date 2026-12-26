// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 David Crespo Tascón
// RaspMetal: in place of the fmt library: SimCoupe formats only messages, which here go out as their format
#pragma once
#include <string>
namespace fmt
{
template <typename... Args> std::string format (const std::string &rFormat, Args &&...) { return rFormat; }
}
