// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <SDL_ttf.h>
#include <Media/Utils.hpp>
#include <Media/Texture.hpp>
#include <Media/TextManager.hpp>

namespace Media
{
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
			SDL_Surface* surface = TTF_RenderUTF8_Blended(font, text.c_str(), sdlColor);
			if (!surface)
			{
				return NULL;
			}

			SDL_Texture* texture = SDL_CreateTextureFromSurface(_render.GetImpl(), surface);
			SDL_FreeSurface(surface);

			if (texture)
			{
				Texture* result = new Texture(texture);
				_textures.insert(std::make_pair(key, result));

				return result;
			}

			return NULL;
		}

		return i->second;
	}
}
