// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef MEDIA_FONT_MANAGER_HPP
#define MEDIA_FONT_MANAGER_HPP

#include <map>
#include <SDL_ttf.h>
#include <Media/Render.hpp>

namespace Media
{
	struct FontKey 
	{
		std::string path;
		int size;

		bool operator<(const FontKey& other) const 
		{
			if (path != other.path) return path < other.path;
			return size < other.size;
		}
	};

	class FontManager
	{
	private:
		typedef std::map<FontKey, TTF_Font*> container;
		container _fonts;
	public:
		FontManager();
		~FontManager();
		void ClearCache();
		TTF_Font* GetFont(const std::string& path, int size);
	};
}

#endif
