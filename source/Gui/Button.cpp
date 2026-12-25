// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <Media/Texture.hpp>
#include <GUI/Button.hpp>

using namespace Gui;

Button::Button(Media::TextManager& textManager, int x, int y, int width, int height, const std::string& text) :
	Widget(x, y, width, height),
	_textManager(textManager),
	_text(text),
	_fontPath(""),
	_fontSize(0),
	_hovered(false),
	_pressed(false),
	_onClick(NULL),
	_userData(NULL)
{
}

void Button::Render(Media::Render& render)
{
	if (!_visible || !_theme)
	{
		return;
	}

	const ButtonStyle& style = _theme->GetButtonStyle(_styleId);
	bool isDown = _pressed && _hovered;

	Media::Texture* tex = style.normalTex;
	Media::Color bgColor = style.normalBg;
	Media::Color textColor = style.textColor;

	if (isDown)
	{
		if (style.pressedTex) tex = style.pressedTex;
		bgColor = style.pressedBg;
		textColor = style.pressedTextColor;
	}
	else if (_hovered)
	{
		if (style.hoverTex) tex = style.hoverTex;
		bgColor = style.hoverBg;
		textColor = style.hoverTextColor;
	}

	if (tex)
	{
		render.Draw(tex, _pos);
	}
	else
	{
		DrawBevelBox(render, _pos, _size, bgColor, style.borderColor,
			style.lightBevel, style.darkBevel, style.useBevel, isDown);
	}

	if (_text.empty())
	{
		return;
	}

	const std::string& font = _fontPath.empty() ? style.fontPath : _fontPath;
	int size = (_fontSize > 0) ? _fontSize : style.fontSize;

	Media::Texture* textTex = _textManager.GetText(font, size, textColor, _text);
	if (textTex)
	{
		const Media::Vec2i& texSize = textTex->Size();
		int offset = isDown ? style.pressOffset : 0;
		Media::Vec2i textPos(
			_pos.x + (_size.x - texSize.x) / 2 + offset,
			_pos.y + (_size.y - texSize.y) / 2 + offset
		);
		render.Draw(textTex, textPos);
	}
}

bool Button::HandleEvent(const Media::Event& event)
{
	if (!_visible)
	{
		return false;
	}

	if (event.Type == Media::IsEventMove)
	{
		_hovered = Contains(event.Move.PosX, event.Move.PosY);
	}
	else if (event.Type == Media::IsEventMouseDown)
	{
		if (event.Mouse.Button == Media::MouseButtonLeft && Contains(event.Mouse.PosX, event.Mouse.PosY))
		{
			_hovered = true;
			_pressed = true;
			return true;
		}
	}
	else if (event.Type == Media::IsEventMouseUp)
	{
		if (event.Mouse.Button == Media::MouseButtonLeft && _pressed)
		{
			bool inside = Contains(event.Mouse.PosX, event.Mouse.PosY);
			_pressed = false;
			_hovered = inside;

			if (inside && _onClick)
			{
				_onClick(_userData);
			}
			return true;
		}
	}

	return false;
}

void Button::SetCallback(ButtonCallback callback, void* userData)
{
	_onClick = callback;
	_userData = userData;
}

void Button::SetText(const std::string& text)
{
	_text = text;
}

void Button::SetFont(const std::string& fontPath, int fontSize)
{
	_fontPath = fontPath;
	_fontSize = fontSize;
}
