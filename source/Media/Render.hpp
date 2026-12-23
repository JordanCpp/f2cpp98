// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef MEDIA_RENDER_HPP
#define MEDIA_RENDER_HPP

#include <Media/Window.hpp>

namespace Media
{
	class Texture;

	class Render
	{
	private:
		Window& _window;
		SDL_Renderer* _render;
	public:
		SDL_Renderer* GetImpl();
		Render(Window& window);
		~Render();
		void Present();
		void Draw(Texture* texture, const Vec2i& dstPos, const Vec2i& dstSize, const Vec2i& srcPos, const Vec2i& srcSize);
		void Draw(Texture* texture, const Vec2i& dstPos);
	};
}

#endif
