// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef MEDIA_RENDER_HPP
#define MEDIA_RENDER_HPP

#include <Media/Window.hpp>
#include <Media/Color.hpp>

typedef void* SDL_GLContext;

namespace Media
{
	class Texture;

	class Render
	{
	private:
		Window& _window;
		SDL_GLContext _context;

		void Setup2DProjection();

	public:
		SDL_GLContext GetImpl();
		Render(Window& window);
		~Render();
		void Present();
		void Draw(Texture* texture, const Vec2i& dstPos, const Vec2i& dstSize, const Vec2i& srcPos, const Vec2i& srcSize);
		void Draw(Texture* texture, const Vec2i& dstPos);
		void Clear(const Color& color = Color());
		void FillRect(const Vec2i& pos, const Vec2i& size, const Color& color);
		void DrawRect(const Vec2i& pos, const Vec2i& size, const Color& color);
	};
}

#endif
