// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <stdexcept>
#include <Media/Render.hpp>
#include <Media/Texture.hpp>

using namespace Media;

const Uint32* Texture::GetImpl() const
{
	return _pixels.empty() ? NULL : &_pixels[0];
}

bool Texture::HasAlpha() const
{
	return _hasAlpha;
}

void Texture::LoadPixels(const Vec2i& size, unsigned char bpp, const unsigned char* pixels, bool useKey, const Color& key)
{
	if (!pixels || size.x <= 0 || size.y <= 0 || (bpp != 3 && bpp != 4))
	{
		throw std::runtime_error("Invalid texture parameters");
	}

	_size = size;
	_hasAlpha = useKey || (bpp == 4);
	_pixels.resize(static_cast<size_t>(size.x * size.y));

	bool anyTransparent = false;

	for (int i = 0; i < size.x * size.y; ++i)
	{
		size_t srcIdx = static_cast<size_t>(i * bpp);

		Uint8 r = pixels[srcIdx + 0];
		Uint8 g = pixels[srcIdx + 1];
		Uint8 b = pixels[srcIdx + 2];
		Uint8 a = (bpp == 4) ? pixels[srcIdx + 3] : 255;

		if (useKey && r == key.r && g == key.g && b == key.b)
		{
			a = 0;
		}

		if (a < 255)
		{
			anyTransparent = true;
		}

		_pixels[static_cast<size_t>(i)] =
			(static_cast<Uint32>(a) << 24) |
			(static_cast<Uint32>(r) << 16) |
			(static_cast<Uint32>(g) << 8) |
			(static_cast<Uint32>(b));
	}

	_hasAlpha = anyTransparent;
}

Texture::Texture(Render& render, const Vec2i& size, unsigned char bpp, unsigned char* pixels) :
	_size(size),
	_hasAlpha(false)
{
	(void)render;
	LoadPixels(size, bpp, pixels, false, Color());
}

Texture::Texture(Render& render, const Vec2i& size, unsigned char bpp, unsigned char* pixels, const Color& key) :
	_size(size),
	_hasAlpha(true)
{
	(void)render;
	LoadPixels(size, bpp, pixels, true, key);
}

Texture::~Texture()
{
}

const Vec2i& Texture::Size() const
{
	return _size;
}
