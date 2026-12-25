// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <SDL.h>
#include <cstring>
#include <stdexcept>
#include <Media/Render.hpp>
#include <Media/Texture.hpp>

using namespace Media;

namespace
{
	inline Uint32 PackARGB(Uint8 r, Uint8 g, Uint8 b, Uint8 a)
	{
		return (static_cast<Uint32>(a) << 24) |
			(static_cast<Uint32>(r) << 16) |
			(static_cast<Uint32>(g) << 8) |
			(static_cast<Uint32>(b));
	}

	inline Uint32 BlendPixel(Uint32 dst, Uint32 src)
	{
		Uint32 a = (src >> 24) & 0xFF;
		if (a == 0)
		{
			return dst;
		}
		if (a == 255)
		{
			return src;
		}

		Uint32 invA = 255 - a;

		Uint32 sr = (src >> 16) & 0xFF;
		Uint32 sg = (src >> 8) & 0xFF;
		Uint32 sb = src & 0xFF;

		Uint32 dr = (dst >> 16) & 0xFF;
		Uint32 dg = (dst >> 8) & 0xFF;
		Uint32 db = dst & 0xFF;

		Uint32 r = (sr * a + dr * invA) >> 8;
		Uint32 g = (sg * a + dg * invA) >> 8;
		Uint32 b = (sb * a + db * invA) >> 8;

		return 0xFF000000u | (r << 16) | (g << 8) | b;
	}
}

SDL_Surface* Render::GetImpl()
{
	return _backBuffer;
}

Render::Render(Window& window) :
	_window(window),
	_screen(NULL),
	_backBuffer(NULL)
{
	_screen = SDL_GetWindowSurface(_window.GetImpl());
	if (!_screen)
	{
		throw std::runtime_error(SDL_GetError());
	}

	Vec2i size = _window.Size();
	_backBuffer = SDL_CreateRGBSurfaceWithFormat(0, size.x, size.y, 32, SDL_PIXELFORMAT_ARGB8888);
	if (!_backBuffer)
	{
		throw std::runtime_error(SDL_GetError());
	}
}

Render::~Render()
{
	if (_backBuffer)
	{
		SDL_FreeSurface(_backBuffer);
		_backBuffer = NULL;
	}
}

void Render::Present()
{
	SDL_BlitSurface(_backBuffer, NULL, _screen, NULL);
	SDL_UpdateWindowSurface(_window.GetImpl());
}

void Render::Draw(Texture* texture, const Vec2i& dstPos, const Vec2i& dstSize, const Vec2i& srcPos, const Vec2i& srcSize)
{
	if (!texture || !texture->GetImpl())
	{
		return;
	}

	if (dstSize.x <= 0 || dstSize.y <= 0 || srcSize.x <= 0 || srcSize.y <= 0)
	{
		return;
	}

	int dstX0 = dstPos.x;
	int dstY0 = dstPos.y;
	int dstX1 = dstPos.x + dstSize.x;
	int dstY1 = dstPos.y + dstSize.y;

	if (dstX0 < 0) dstX0 = 0;
	if (dstY0 < 0) dstY0 = 0;
	if (dstX1 > _backBuffer->w) dstX1 = _backBuffer->w;
	if (dstY1 > _backBuffer->h) dstY1 = _backBuffer->h;

	if (dstX0 >= dstX1 || dstY0 >= dstY1)
	{
		return;
	}

	const Uint32* texPixels = texture->GetImpl();
	int texW = texture->Size().x;
	int texH = texture->Size().y;

	Uint8* dstBytes = static_cast<Uint8*>(_backBuffer->pixels);
	int dstPitch = _backBuffer->pitch;

	if (dstSize.x == srcSize.x && dstSize.y == srcSize.y)
	{
		int offsetX = dstX0 - dstPos.x;
		int offsetY = dstY0 - dstPos.y;

		int sX0 = srcPos.x + offsetX;
		int sY0 = srcPos.y + offsetY;
		int copyW = dstX1 - dstX0;
		int copyH = dstY1 - dstY0;

		if (sX0 < 0)
		{
			dstX0 -= sX0;
			copyW += sX0;
			sX0 = 0;
		}
		if (sY0 < 0)
		{
			dstY0 -= sY0;
			copyH += sY0;
			sY0 = 0;
		}
		if (sX0 + copyW > texW) copyW = texW - sX0;
		if (sY0 + copyH > texH) copyH = texH - sY0;

		if (copyW <= 0 || copyH <= 0)
		{
			return;
		}

		if (!texture->HasAlpha())
		{
			for (int y = 0; y < copyH; ++y)
			{
				Uint32* dstRow = reinterpret_cast<Uint32*>(dstBytes + (dstY0 + y) * dstPitch) + dstX0;
				const Uint32* srcRow = texPixels + (sY0 + y) * texW + sX0;
				std::memcpy(dstRow, srcRow, static_cast<size_t>(copyW) * sizeof(Uint32));
			}
		}
		else
		{
			for (int y = 0; y < copyH; ++y)
			{
				Uint32* dstRow = reinterpret_cast<Uint32*>(dstBytes + (dstY0 + y) * dstPitch) + dstX0;
				const Uint32* srcRow = texPixels + (sY0 + y) * texW + sX0;

				for (int x = 0; x < copyW; ++x)
				{
					dstRow[x] = BlendPixel(dstRow[x], srcRow[x]);
				}
			}
		}
		return;
	}

	int stepX = (srcSize.x << 16) / dstSize.x;
	int stepY = (srcSize.y << 16) / dstSize.y;

	int startSrcX = (srcPos.x << 16) + (dstX0 - dstPos.x) * stepX;
	int curSrcY = (srcPos.y << 16) + (dstY0 - dstPos.y) * stepY;

	for (int y = dstY0; y < dstY1; ++y)
	{
		int sy = curSrcY >> 16;
		if (sy >= 0 && sy < texH)
		{
			Uint32* dstRow = reinterpret_cast<Uint32*>(dstBytes + y * dstPitch);
			const Uint32* srcRow = texPixels + sy * texW;
			int curSrcX = startSrcX;

			for (int x = dstX0; x < dstX1; ++x)
			{
				int sx = curSrcX >> 16;
				if (sx >= 0 && sx < texW)
				{
					dstRow[x] = BlendPixel(dstRow[x], srcRow[sx]);
				}
				curSrcX += stepX;
			}
		}
		curSrcY += stepY;
	}
}

void Render::Draw(Texture* texture, const Vec2i& dstPos)
{
	Draw(texture, dstPos, texture->Size(), Vec2i(0, 0), texture->Size());
}

void Render::Clear(const Color& color)
{
	Uint32 pixel = PackARGB(color.r, color.g, color.b, color.a);
	SDL_FillRect(_backBuffer, NULL, pixel);
}

void Render::FillRect(const Vec2i& pos, const Vec2i& size, const Color& color)
{
	if (size.x <= 0 || size.y <= 0 || color.a == 0)
	{
		return;
	}

	if (color.a == 255)
	{
		SDL_Rect rect = { pos.x, pos.y, size.x, size.y };
		SDL_FillRect(_backBuffer, &rect, PackARGB(color.r, color.g, color.b, 255));
		return;
	}

	int x0 = pos.x < 0 ? 0 : pos.x;
	int y0 = pos.y < 0 ? 0 : pos.y;
	int x1 = (pos.x + size.x > _backBuffer->w) ? _backBuffer->w : (pos.x + size.x);
	int y1 = (pos.y + size.y > _backBuffer->h) ? _backBuffer->h : (pos.y + size.y);

	Uint32 src = PackARGB(color.r, color.g, color.b, color.a);
	Uint8* dstBytes = static_cast<Uint8*>(_backBuffer->pixels);
	int dstPitch = _backBuffer->pitch;

	for (int y = y0; y < y1; ++y)
	{
		Uint32* row = reinterpret_cast<Uint32*>(dstBytes + y * dstPitch);
		for (int x = x0; x < x1; ++x)
		{
			row[x] = BlendPixel(row[x], src);
		}
	}
}

void Render::DrawRect(const Vec2i& pos, const Vec2i& size, const Color& color)
{
	if (size.x <= 0 || size.y <= 0 || color.a == 0)
	{
		return;
	}

	FillRect(Vec2i(pos.x, pos.y), Vec2i(size.x, 1), color);
	if (size.y > 1)
	{
		FillRect(Vec2i(pos.x, pos.y + size.y - 1), Vec2i(size.x, 1), color);
	}

	if (size.y > 2)
	{
		FillRect(Vec2i(pos.x, pos.y + 1), Vec2i(1, size.y - 2), color);
		if (size.x > 1)
		{
			FillRect(Vec2i(pos.x + size.x - 1, pos.y + 1), Vec2i(1, size.y - 2), color);
		}
	}
}
