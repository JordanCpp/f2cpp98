// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <SDL_opengl.h>
#include <stdexcept>
#include <vector>
#include <Media/Render.hpp>
#include <Media/Texture.hpp>

using namespace Media;

namespace
{
	int NextPowerOfTwo(int value)
	{
		int pot = 1;
		while (pot < value)
		{
			pot <<= 1;
		}
		return pot;
	}
}

GLuint Texture::GetImpl() const
{
	return _texture;
}

void Texture::UploadPixels(const Vec2i& size, unsigned char bpp, const unsigned char* pixels, bool useKey, const Color& key)
{
	if (!pixels || size.x <= 0 || size.y <= 0 || (bpp != 3 && bpp != 4))
	{
		throw std::runtime_error("Invalid texture parameters");
	}

	_glSize.x = NextPowerOfTwo(size.x);
	_glSize.y = NextPowerOfTwo(size.y);

	std::vector<unsigned char> rgbaBuffer(_glSize.x * _glSize.y * 4, 0);

	for (int y = 0; y < size.y; ++y)
	{
		for (int x = 0; x < size.x; ++x)
		{
			size_t srcIdx = static_cast<size_t>((y * size.x + x) * bpp);
			size_t dstIdx = static_cast<size_t>((y * _glSize.x + x) * 4);

			unsigned char r = pixels[srcIdx + 0];
			unsigned char g = pixels[srcIdx + 1];
			unsigned char b = pixels[srcIdx + 2];
			unsigned char a = (bpp == 4) ? pixels[srcIdx + 3] : 255;

			if (useKey && r == key.r && g == key.g && b == key.b)
			{
				a = 0;
			}

			rgbaBuffer[dstIdx + 0] = r;
			rgbaBuffer[dstIdx + 1] = g;
			rgbaBuffer[dstIdx + 2] = b;
			rgbaBuffer[dstIdx + 3] = a;
		}
	}

	glGenTextures(1, &_texture);
	if (_texture == 0)
	{
		throw std::runtime_error("glGenTextures failed");
	}

	glBindTexture(GL_TEXTURE_2D, _texture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTexImage2D(
		GL_TEXTURE_2D,
		0,
		GL_RGBA8,
		_glSize.x,
		_glSize.y,
		0,
		GL_RGBA,
		GL_UNSIGNED_BYTE,
		&rgbaBuffer[0]
	);

	GLenum err = glGetError();
	if (err != GL_NO_ERROR)
	{
		glDeleteTextures(1, &_texture);
		_texture = 0;
		throw std::runtime_error("glTexImage2D failed");
	}

	glBindTexture(GL_TEXTURE_2D, 0);
}

Texture::Texture(Render& render, const Vec2i& size, unsigned char bpp, unsigned char* pixels) :
	_texture(0),
	_size(size),
	_glSize(size)
{
	(void)render;
	UploadPixels(size, bpp, pixels, false, Color());
}

Texture::Texture(Render& render, const Vec2i& size, unsigned char bpp, unsigned char* pixels, const Color& key) :
	_texture(0),
	_size(size),
	_glSize(size)
{
	(void)render;
	UploadPixels(size, bpp, pixels, true, key);
}

Texture::~Texture()
{
	if (_texture != 0)
	{
		glDeleteTextures(1, &_texture);
		_texture = 0;
	}
}

const Vec2i& Texture::Size() const
{
	return _size;
}

const Vec2i& Texture::GlSize() const
{
	return _glSize;
}
