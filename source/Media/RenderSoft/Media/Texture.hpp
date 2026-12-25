// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef MEDIA_TEXTURE_HPP
#define MEDIA_TEXTURE_HPP

#include <vector>
#include <SDL_stdinc.h>
#include <Media/Color.hpp>
#include <Media/Vec2i.hpp>

namespace Media
{
	class Render;

	class Texture
	{
	private:
		std::vector<Uint32> _pixels;
		Vec2i               _size;
		bool                _hasAlpha;

		void LoadPixels(const Vec2i& size, unsigned char bpp, const unsigned char* pixels, bool useKey, const Color& key);

	public:
		const Uint32* GetImpl() const;
		bool HasAlpha() const;

		Texture(Render& render, const Vec2i& size, unsigned char bpp, unsigned char* pixels);
		Texture(Render& render, const Vec2i& size, unsigned char bpp, unsigned char* pixels, const Color& key);
		~Texture();

		const Vec2i& Size() const;
	};
}

#endif
