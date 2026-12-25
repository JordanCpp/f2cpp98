// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <SDL.h>
#include <stdexcept>
#include <Media/Render.hpp>
#include <Media/Texture.hpp>

namespace Media
{
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
	const uint32_t R_MASK = 0xff000000;
	const uint32_t G_MASK = 0x00ff0000;
	const uint32_t B_MASK = 0x0000ff00;
	const uint32_t A_MASK = 0x000000ff;
#else
	const uint32_t R_MASK = 0x000000ff;
	const uint32_t G_MASK = 0x0000ff00;
	const uint32_t B_MASK = 0x00ff0000;
	const uint32_t A_MASK = 0xff000000;
#endif

	SDL_Texture* Texture::GetImpl()
	{
		return _texture;
	}

	Texture::Texture(SDL_Texture* texture) :
		_texture(texture)
	{
		int w = 0;
		int	h = 0;
		SDL_QueryTexture(_texture, nullptr, nullptr, &w, &h);

		_size = Vec2i(w, h);
	}

	Texture::Texture(Render& render, const Vec2i& size, unsigned char bpp, unsigned char* pixels) :
		_texture(NULL),
		_size(size)
	{
		SDL_Surface* surface = SDL_CreateRGBSurfaceFrom(pixels, size.x, size.y, 8 * bpp, size.x * bpp, R_MASK, G_MASK, B_MASK, A_MASK);

		if (!surface)
		{
			throw std::runtime_error(SDL_GetError());
		}

		_texture = SDL_CreateTextureFromSurface(render.GetImpl(), surface);

		if (!_texture)
		{
			throw std::runtime_error(SDL_GetError());
		}

		SDL_FreeSurface(surface);
	}

	Texture::Texture(Render& render, const Vec2i& size, unsigned char bpp, unsigned char* pixels, const Color& key) :
		_texture(nullptr),
		_size(size)
	{
		SDL_Surface* surface = SDL_CreateRGBSurfaceFrom(pixels, size.x, size.y, 8 * bpp, size.x * bpp, R_MASK, G_MASK, B_MASK, A_MASK);

		if (!surface)
		{
			throw std::runtime_error(SDL_GetError());
		}

		int colorKey = SDL_SetColorKey(surface, SDL_TRUE, SDL_MapRGB(surface->format, key.r, key.g, key.b));

		if (colorKey != 0)
		{
			throw std::runtime_error(SDL_GetError());
		}

		_texture = SDL_CreateTextureFromSurface(render.GetImpl(), surface);

		if (!_texture)
		{
			throw std::runtime_error(SDL_GetError());
		}

		SDL_FreeSurface(surface);
	}

	Texture::~Texture()
	{
		if (_texture)
		{
			SDL_DestroyTexture(_texture);
		}
	}

	const Vec2i& Texture::Size() const
	{
		return _size;
	}
}
