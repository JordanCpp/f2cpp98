// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <SDL_ttf.h>
#include <Media/Utils.hpp>
#include <Media/Texture.hpp>
#include <Media/TextManager.hpp>

using namespace Media;

TextManager::TextManager(Render& render, FontManager& fontManager) :
	_render(render),
	_fontManager(fontManager)
{
}

TextManager::~TextManager()
{
	ClearCache();
}

void TextManager::ClearCache()
{
	for (container::iterator i = _textures.begin(); i != _textures.end(); ++i)
	{
		delete i->second;
	}

	_textures.clear();
}

Texture* TextManager::GetText(const std::string& fontPath, int fontSize, const Color& color, const std::string& text)
{
	TextKey key;
	key.fontPath = fontPath;
	key.fontSize = fontSize;
	key.color = color;
	key.text = text;

	container::iterator i = _textures.find(key);

	if (i == _textures.end())
	{
		TTF_Font* font = _fontManager.GetFont(fontPath, fontSize);
		if (!font)
		{
			return NULL;
		}

		SDL_Color sdlColor = { color.r, color.g, color.b, color.a };
		SDL_Surface* rawSurface = TTF_RenderUTF8_Blended(font, text.c_str(), sdlColor);
		if (!rawSurface)
		{
			return NULL;
		}

		// Приводим к строгому формату RGBA8888 без лишнего выравнивания (pitch == w * 4)
		SDL_Surface* rgbaSurface = SDL_ConvertSurfaceFormat(rawSurface, SDL_PIXELFORMAT_RGBA32, 0);
		SDL_FreeSurface(rawSurface);

		if (!rgbaSurface)
		{
			return NULL;
		}

		Texture* result = NULL;
		try
		{
			Vec2i size(rgbaSurface->w, rgbaSurface->h);
			unsigned char* pixels = static_cast<unsigned char*>(rgbaSurface->pixels);
			result = new Texture(_render, size, 4, pixels);
		}
		catch (...)
		{
			SDL_FreeSurface(rgbaSurface);
			throw;
		}

		SDL_FreeSurface(rgbaSurface);
		_textures.insert(std::make_pair(key, result));
		return result;
	}

	return i->second;
}
