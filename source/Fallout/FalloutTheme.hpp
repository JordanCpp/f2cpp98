// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef FALLOUT_THEME_HPP
#define FALLOUT_THEME_HPP

#include <GUI/Theme.hpp>

namespace Fallout
{
	enum UiStyle
	{
		UiStyleDefault = 0,
		UiStyleRedButton = 1
	};

	class FalloutTheme : public Gui::Theme
	{
	public:
		FalloutTheme();
	};
}

#endif
