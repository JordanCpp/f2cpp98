// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef MEDIA_COLOR_HPP
#define MEDIA_COLOR_HPP

namespace Media
{
	class Color
	{
	public:
		Color();
		Color(unsigned char pr, unsigned char pg, unsigned char pb, unsigned char pa = 255);
		unsigned char r;
		unsigned char g;
		unsigned char b;
		unsigned char a;
	};
}

#endif
