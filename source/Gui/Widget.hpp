// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef GUI_WIDGET_HPP
#define GUI_WIDGET_HPP

#include <Media/Color.hpp>
#include <Media/Event.hpp>
#include <Media/Render.hpp>
#include <Media/Vec2i.hpp>

namespace Gui
{
	class Widget
	{
	protected:
		Media::Vec2i _pos;
		Media::Vec2i _size;
		Media::Color _backgroundColor;
		bool         _visible;

	public:
		Widget(int x, int y, int width, int height) :
			_pos(x, y),
			_size(width, height),
			_backgroundColor(60, 60, 60, 255),
			_visible(true)
		{
		}

		virtual ~Widget() {}

		virtual void Render(Media::Render& render) = 0;
		virtual bool HandleEvent(const Media::Event& event) { (void)event; return false; }
		virtual void Update(unsigned int dtMs) { (void)dtMs; }

		void SetPosition(int x, int y) { _pos = Media::Vec2i(x, y); }
		void SetSize(int width, int height) { _size = Media::Vec2i(width, height); }

		int GetX() const { return _pos.x; }
		int GetY() const { return _pos.y; }
		int GetWidth() const { return _size.x; }
		int GetHeight() const { return _size.y; }
		void SetVisible(bool visible) { _visible = visible; }
		bool IsVisible() const { return _visible; }

		bool Contains(int px, int py) const
		{
			return (px >= _pos.x && px < _pos.x + _size.x &&
				py >= _pos.y && py < _pos.y + _size.y);
		}
	};
}

#endif
