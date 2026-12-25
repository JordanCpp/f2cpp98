// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef MEDIA_TEXTURE_HPP
#define MEDIA_TEXTURE_HPP

#include <Media/Color.hpp>
#include <Media/Vec2i.hpp>

struct SDL_Texture;

namespace Media
{
	class Render;

	class Texture
	{
	private:
		SDL_Texture* _texture;
		Vec2i        _size;
	public:
		SDL_Texture* GetImpl();
		Texture(SDL_Texture* texture);
		Texture(Render& render, const Vec2i& size, unsigned char bpp, unsigned char* pixels);
		Texture(Render& render, const Vec2i& size, unsigned char bpp, unsigned char* pixels, const Color& key);
		~Texture();
		const Vec2i& Size() const;
	};
}

#endif
