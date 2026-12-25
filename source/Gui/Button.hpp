// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef GUI_BUTTON_HPP
#define GUI_BUTTON_HPP

#include <string>
#include <GUI/Widget.hpp>
#include <Media/TextManager.hpp>

namespace Gui
{
	typedef void (*ButtonCallback)(void* userData);

	class Button : public Widget
	{
	private:
		Media::TextManager& _textManager;
		std::string         _text;
		std::string         _fontPath;
		int                 _fontSize;
		bool                _hovered;
		bool                _pressed;
		ButtonCallback      _onClick;
		void* _userData;

	public:
		Button(Media::TextManager& textManager, int x, int y, int width, int height, const std::string& text);

		virtual void Render(Media::Render& render);
		virtual bool HandleEvent(const Media::Event& event);

		void SetCallback(ButtonCallback callback, void* userData = NULL);
		void SetText(const std::string& text);
		void SetFont(const std::string& fontPath, int fontSize);

		const std::string& GetText() const { return _text; }
		bool IsHovered() const { return _hovered; }
		bool IsPressed() const { return _pressed; }
	};
}

#endif
