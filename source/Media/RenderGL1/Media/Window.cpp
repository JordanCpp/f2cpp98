// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <SDL.h>
#include <stdexcept>
#include <Media/Window.hpp>

using namespace Media;

SDL_Window* Window::GetImpl()
{
	return _window;
}

Window::Window(const Vec2i& size, const std::string& title) :
	_window(NULL),
	_size(size)
{
	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		throw std::runtime_error(SDL_GetError());
	}

	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

	_window = SDL_CreateWindow(
		title.c_str(),
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		size.x,
		size.y,
		SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL
	);

	if (!_window)
	{
		SDL_Quit();
		throw std::runtime_error(SDL_GetError());
	}
}

Window::~Window()
{
	if (_window)
	{
		SDL_DestroyWindow(_window);
		_window = NULL;
	}

	SDL_Quit();
}

const Vec2i& Window::Size() const
{
	return _size;
}

bool Window::HasFocus() const
{
	return _window && ((SDL_GetWindowFlags(_window) & SDL_WINDOW_INPUT_FOCUS) != 0);
}
