// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef MEDIA_TEXTURE_HPP
#define MEDIA_TEXTURE_HPP

#include <Media/Color.hpp>
#include <Media/Vec2i.hpp>

typedef unsigned int GLuint;

namespace Media
{
	class Render;

	class Texture
	{
	private:
		GLuint _texture;
		Vec2i  _size;
		Vec2i  _glSize;

		void UploadPixels(const Vec2i& size, unsigned char bpp, const unsigned char* pixels, bool useKey, const Color& key);

	public:
		GLuint GetImpl() const;
		Texture(Render& render, const Vec2i& size, unsigned char bpp, unsigned char* pixels);
		Texture(Render& render, const Vec2i& size, unsigned char bpp, unsigned char* pixels, const Color& key);
		~Texture();

		const Vec2i& Size() const;
		const Vec2i& GlSize() const;
	};
}

#endif
