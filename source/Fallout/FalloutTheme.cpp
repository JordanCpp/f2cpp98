// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <Fallout/FalloutTheme.hpp>

using namespace Fallout;

FalloutTheme::FalloutTheme()
{
	const std::string fontPath = "data/fonts/Fallout-Classic-Dialog-Regular.ttf";

	Gui::ButtonStyle btn;
	btn.fontPath = fontPath;
	btn.fontSize = 16;
	btn.normalBg = Media::Color(58, 62, 52, 255);
	btn.hoverBg = Media::Color(72, 78, 65, 255);
	btn.pressedBg = Media::Color(42, 46, 38, 255);
	btn.borderColor = Media::Color(20, 22, 18, 255);
	btn.lightBevel = Media::Color(115, 122, 104, 255);
	btn.darkBevel = Media::Color(30, 33, 27, 255);
	btn.useBevel = true;
	btn.textColor = Media::Color(55, 215, 55, 255);
	btn.hoverTextColor = Media::Color(110, 255, 110, 255);
	btn.pressedTextColor = Media::Color(110, 255, 110, 255);
	btn.pressOffset = 1;
	SetDefaultButtonStyle(btn);

	Gui::ButtonStyle redBtn = btn;
	redBtn.normalBg = Media::Color(120, 32, 28, 255);
	redBtn.hoverBg = Media::Color(145, 40, 35, 255);
	redBtn.pressedBg = Media::Color(85, 20, 18, 255);
	redBtn.lightBevel = Media::Color(185, 65, 58, 255);
	redBtn.darkBevel = Media::Color(60, 14, 12, 255);
	redBtn.textColor = Media::Color(235, 210, 160, 255);
	redBtn.hoverTextColor = Media::Color(255, 235, 190, 255);
	redBtn.pressedTextColor = Media::Color(215, 190, 140, 255);
	SetButtonStyle(UiStyleRedButton, redBtn);

	Gui::ComboBoxStyle combo;
	combo.fontPath = fontPath;
	combo.fontSize = 14;
	combo.bgColor = Media::Color(18, 26, 18, 255);
	combo.listBgColor = Media::Color(14, 20, 14, 255);
	combo.selectedBgColor = Media::Color(55, 215, 55, 255);
	combo.borderColor = Media::Color(20, 22, 18, 255);
	combo.lightBevel = Media::Color(95, 102, 86, 255);
	combo.darkBevel = Media::Color(10, 14, 10, 255);
	combo.useBevel = true;
	combo.textColor = Media::Color(55, 215, 55, 255);
	combo.selectedTextColor = Media::Color(18, 26, 18, 255);
	combo.paddingX = 8;
	SetDefaultComboBoxStyle(combo);
}
