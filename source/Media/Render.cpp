// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <SDL.h>
#include <stdexcept>
#include <Media/Render.hpp>
#include <Media/Texture.hpp>

namespace Media
{
	SDL_Renderer* Render::GetImpl()
	{
		return _render;
	}

	Render::Render(Window& window) :
		_window(window),
		_render(NULL)
	{
		_render = SDL_CreateRenderer(_window.GetImpl(), -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
		if (!_render)
		{
			throw std::runtime_error(SDL_GetError());
		}
	}

	Render::~Render()
	{
		if (_render)
		{
			SDL_DestroyRenderer(_render);
			_render = NULL;
		}
	}

	void Render::Present()
	{
		SDL_RenderPresent(_render);
	}

	void Render::Draw(Texture* texture, const Vec2i& dstPos, const Vec2i& dstSize, const Vec2i& srcPos, const Vec2i& srcSize)
	{
		SDL_Rect dstRect = { dstPos.x ,dstPos.y, dstSize.x, dstSize.y };
		SDL_Rect srcRect = { srcPos.x ,srcPos.y, srcSize.x, srcSize.y };

		SDL_RenderCopy(_render, texture->GetImpl(), &srcRect, &dstRect);
	}

	void Render::Draw(Texture* texture, const Vec2i& dstPos)
	{
		Draw(texture, dstPos, texture->Size(), Vec2i(0, 0), texture->Size());
	}

	void Render::Clear(const Color& color)
	{
		SDL_SetRenderDrawColor(_render, color.r, color.g, color.b, color.a);
		SDL_RenderClear(_render);
	}

	void Render::FillRect(const Vec2i& pos, const Vec2i& size, const Color& color)
	{
		SDL_Rect rect = { pos.x, pos.y, size.x, size.y };
		SDL_SetRenderDrawColor(_render, color.r, color.g, color.b, color.a);
		SDL_RenderFillRect(_render, &rect);
	}

	void Render::DrawRect(const Vec2i& pos, const Vec2i& size, const Color& color)
	{
		SDL_Rect rect = { pos.x, pos.y, size.x, size.y };
		SDL_SetRenderDrawColor(_render, color.r, color.g, color.b, color.a);
		SDL_RenderDrawRect(_render, &rect);
	}
}
