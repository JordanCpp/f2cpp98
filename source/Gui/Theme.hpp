// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef GUI_THEME_HPP
#define GUI_THEME_HPP

#include <map>
#include <string>
#include <Media/Color.hpp>
#include <Media/Texture.hpp>

namespace Gui
{
	struct ButtonStyle
	{
		std::string     fontPath;
		int             fontSize;

		Media::Color    normalBg;
		Media::Color    hoverBg;
		Media::Color    pressedBg;

		Media::Color    borderColor;
		Media::Color    lightBevel;
		Media::Color    darkBevel;
		bool            useBevel;

		Media::Color    textColor;
		Media::Color    hoverTextColor;
		Media::Color    pressedTextColor;
		int             pressOffset;

		Media::Texture* normalTex;
		Media::Texture* hoverTex;
		Media::Texture* pressedTex;

		ButtonStyle();
	};

	struct ComboBoxStyle
	{
		std::string     fontPath;
		int             fontSize;

		Media::Color    bgColor;
		Media::Color    listBgColor;
		Media::Color    selectedBgColor;

		Media::Color    borderColor;
		Media::Color    lightBevel;
		Media::Color    darkBevel;
		bool            useBevel;

		Media::Color    textColor;
		Media::Color    selectedTextColor;
		int             paddingX;

		int             scrollbarWidth;
		Media::Color    scrollbarBgColor;
		Media::Color    scrollbarThumbColor;

		ComboBoxStyle();
	};

	class Theme
	{
	private:
		ButtonStyle                _defaultButton;
		ComboBoxStyle              _defaultComboBox;
		std::map<int, ButtonStyle> _buttonStyles;

	public:
		Theme();
		virtual ~Theme() {}

		void SetDefaultButtonStyle(const ButtonStyle& style);
		void SetButtonStyle(int styleId, const ButtonStyle& style);
		const ButtonStyle& GetButtonStyle(int styleId = 0) const;

		void SetDefaultComboBoxStyle(const ComboBoxStyle& style);
		const ComboBoxStyle& GetComboBoxStyle() const;
	};
}

#endif
