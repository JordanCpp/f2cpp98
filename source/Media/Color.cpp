// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <Media/Color.hpp>

namespace Media
{
	Color::Color() :
		r(0),
		g(0),
		b(0),
		a(255)
	{
	}

	Color::Color(unsigned char pr, unsigned char pg, unsigned char pb, unsigned char pa) :
		r(pr),
		g(pg),
		b(pb),
		a(pa)
	{
	}
}
