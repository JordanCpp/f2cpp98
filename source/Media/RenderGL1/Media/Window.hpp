// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef MEDIA_WINDOW_HPP
#define MEDIA_WINDOW_HPP

#include <string>
#include <Media/Vec2i.hpp>

struct SDL_Window;

namespace Media
{
	class Window
	{
	private:
		SDL_Window* _window;
		Vec2i       _size;	
	public:
		SDL_Window* GetImpl();
		Window(const Vec2i& size, const std::string& title);
		~Window();
		const Vec2i& Size() const;
		bool HasFocus() const;
	};
}

#endif
