// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <SDL.h>
#include <sstream>
#include <Media/Utils.hpp>

std::string Media::intToString(int value)
{
	std::ostringstream oss;
	oss << value;
	return oss.str();
}

unsigned int Media::GetTicks()
{
	return static_cast<unsigned int>(SDL_GetTicks());
}
