// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <GUI/Theme.hpp>

using namespace Gui;

ButtonStyle::ButtonStyle() :
	fontPath(""),
	fontSize(16),
	normalBg(60, 60, 60, 255),
	hoverBg(90, 90, 90, 255),
	pressedBg(40, 40, 40, 255),
	borderColor(120, 120, 120, 255),
	lightBevel(150, 150, 150, 255),
	darkBevel(30, 30, 30, 255),
	useBevel(false),
	textColor(220, 220, 220, 255),
	hoverTextColor(255, 255, 255, 255),
	pressedTextColor(200, 200, 200, 255),
	pressOffset(0),
	normalTex(NULL),
	hoverTex(NULL),
	pressedTex(NULL)
{
}

ComboBoxStyle::ComboBoxStyle() :
	fontPath(""),
	fontSize(14),
	bgColor(50, 50, 50, 255),
	listBgColor(40, 40, 40, 255),
	selectedBgColor(70, 110, 170, 255),
	borderColor(120, 120, 120, 255),
	lightBevel(150, 150, 150, 255),
	darkBevel(30, 30, 30, 255),
	useBevel(false),
	textColor(230, 230, 230, 255),
	selectedTextColor(255, 255, 255, 255),
	paddingX(6),
	scrollbarWidth(14),
	scrollbarBgColor(30, 30, 30, 255),
	scrollbarThumbColor(100, 100, 100, 255)
{
}

Theme::Theme()
{
}

void Theme::SetDefaultButtonStyle(const ButtonStyle& style)
{
	_defaultButton = style;
}

void Theme::SetButtonStyle(int styleId, const ButtonStyle& style)
{
	_buttonStyles[styleId] = style;
}

const ButtonStyle& Theme::GetButtonStyle(int styleId) const
{
	std::map<int, ButtonStyle>::const_iterator it = _buttonStyles.find(styleId);
	if (it != _buttonStyles.end())
	{
		return it->second;
	}
	return _defaultButton;
}

void Theme::SetDefaultComboBoxStyle(const ComboBoxStyle& style)
{
	_defaultComboBox = style;
}

const ComboBoxStyle& Theme::GetComboBoxStyle() const
{
	return _defaultComboBox;
}
