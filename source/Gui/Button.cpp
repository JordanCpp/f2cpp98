// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <Media/Texture.hpp>
#include <GUI/Button.hpp>

using namespace Gui;

Button::Button(Media::TextManager& textManager, int x, int y, int width, int height, const std::string& text) :
	Widget(x, y, width, height),
	_textManager(textManager),
	_text(text),
	_fontPath("data/fonts/Fallout-Classic-Dialog-Regular.ttf"),
	_fontSize(16),
	_textColor(220, 220, 220, 255),
	_borderColor(120, 120, 120, 255),
	_hoverColor(90, 90, 90, 255),
	_pressedColor(40, 40, 40, 255),
	_hovered(false),
	_pressed(false),
	_onClick(NULL),
	_userData(NULL)
{
}

void Button::Render(Media::Render& render)
{
	if (!_visible)
	{
		return;
	}

	Media::Color currentColor = _backgroundColor;
	if (_pressed && _hovered)
	{
		currentColor = _pressedColor;
	}
	else if (_hovered)
	{
		currentColor = _hoverColor;
	}

	render.FillRect(_pos, _size, currentColor);
	render.DrawRect(_pos, _size, _borderColor);

	if (_text.empty())
	{
		return;
	}

	Media::Texture* textTex = _textManager.GetText(_fontPath, _fontSize, _textColor, _text);
	if (textTex)
	{
		const Media::Vec2i& texSize = textTex->Size();
		Media::Vec2i textPos(
			_pos.x + (_size.x - texSize.x) / 2,
			_pos.y + (_size.y - texSize.y) / 2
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

void Button::SetTextColor(const Media::Color& color)
{
	_textColor = color;
}

void Button::SetBackgroundColor(const Media::Color& color)
{
	_backgroundColor = color;
}

void Button::SetHoverColor(const Media::Color& color)
{
	_hoverColor = color;
}

void Button::SetPressedColor(const Media::Color& color)
{
	_pressedColor = color;
}

void Button::SetBorderColor(const Media::Color& color)
{
	_borderColor = color;
}

void Button::SetFont(const std::string& fontPath, int fontSize)
{
	_fontPath = fontPath;
	_fontSize = fontSize;
}
