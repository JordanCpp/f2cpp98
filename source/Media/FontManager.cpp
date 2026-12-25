// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <SDL_ttf.h>
#include <stdexcept>
#include <Media/Utils.hpp>
#include <Media/FontManager.hpp>

namespace Media
{
	FontManager::FontManager()
	{
		if (TTF_Init() < 0) 
		{
			throw std::runtime_error(TTF_GetError());
		}
	}

	FontManager::~FontManager()
	{
		ClearCache();
	}

	void FontManager::ClearCache()
	{
		for (container::iterator i = _fonts.begin(); i != _fonts.end(); ++i)
		{
			if (i->second)
			{
				TTF_CloseFont(i->second);
			}
		}

		_fonts.clear();
	}

	TTF_Font* FontManager::GetFont(const std::string& path, int size)
	{
		FontKey key;
		key.path = path;
		key.size = size;

		container::iterator i = _fonts.find(key);

		if (i == _fonts.end())
		{
			TTF_Font* font = TTF_OpenFont(path.c_str(), size);

			if (font)
			{
				_fonts.insert(std::make_pair(key, font));

				return font;
			}

			return NULL;
		}

		return i->second;
	}
}
