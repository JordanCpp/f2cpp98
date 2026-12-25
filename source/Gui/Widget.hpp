// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef GUI_WIDGET_HPP
#define GUI_WIDGET_HPP

#include <cstddef>
#include <Media/Color.hpp>
#include <Media/Event.hpp>
#include <Media/Render.hpp>
#include <Media/Vec2i.hpp>
#include <GUI/Theme.hpp>

namespace Gui
{
	class Widget
	{
	protected:
		Media::Vec2i _pos;
		Media::Vec2i _size;
		bool         _visible;
		int          _styleId;
		const Theme* _theme;

		void DrawBevelBox(Media::Render& render, const Media::Vec2i& pos, const Media::Vec2i& size,
			const Media::Color& bg, const Media::Color& border,
			const Media::Color& light, const Media::Color& dark, bool useBevel, bool sunken) const
		{
			render.FillRect(pos, size, bg);
			render.DrawRect(pos, size, border);

			if (!useBevel || size.x < 4 || size.y < 4)
			{
				return;
			}

			const Media::Color& topLeft = sunken ? dark : light;
			const Media::Color& bottomRight = sunken ? light : dark;

			render.FillRect(Media::Vec2i(pos.x + 1, pos.y + 1), Media::Vec2i(size.x - 2, 1), topLeft);
			render.FillRect(Media::Vec2i(pos.x + 1, pos.y + 1), Media::Vec2i(1, size.y - 2), topLeft);
			render.FillRect(Media::Vec2i(pos.x + 1, pos.y + size.y - 2), Media::Vec2i(size.x - 2, 1), bottomRight);
			render.FillRect(Media::Vec2i(pos.x + size.x - 2, pos.y + 1), Media::Vec2i(1, size.y - 2), bottomRight);
		}

	public:
		Widget(int x, int y, int width, int height) :
			_pos(x, y),
			_size(width, height),
			_visible(true),
			_styleId(0),
			_theme(NULL)
		{
		}

		virtual ~Widget() {}

		virtual void Render(Media::Render& render) = 0;
		virtual bool HandleEvent(const Media::Event& event) { (void)event; return false; }
		virtual void Update(unsigned int dtMs) { (void)dtMs; }

		void SetPosition(int x, int y) { _pos = Media::Vec2i(x, y); }
		void SetSize(int width, int height) { _size = Media::Vec2i(width, height); }
		void SetVisible(bool visible) { _visible = visible; }
		void SetStyleId(int styleId) { _styleId = styleId; }
		void SetTheme(const Theme* theme) { _theme = theme; }

		int GetX() const { return _pos.x; }
		int GetY() const { return _pos.y; }
		int GetWidth() const { return _size.x; }
		int GetHeight() const { return _size.y; }
		bool IsVisible() const { return _visible; }
		int GetStyleId() const { return _styleId; }
		const Theme* GetTheme() const { return _theme; }

		bool Contains(int px, int py) const
		{
			return (px >= _pos.x && px < _pos.x + _size.x && py >= _pos.y && py < _pos.y + _size.y);
		}
	};
}

#endif
