// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef MEDIA_TEXT_MANAGER_HPP
#define MEDIA_TEXT_MANAGER_HPP

#include <Media/Color.hpp>
#include <Media/FontManager.hpp>

namespace Media
{
    struct TextKey 
    {
        std::string fontPath;
        int fontSize;
        Media::Color color;
        std::string text;

        bool operator<(const TextKey& other) const {
            if (fontPath != other.fontPath) return fontPath < other.fontPath;
            if (fontSize != other.fontSize) return fontSize < other.fontSize;
            if (color.r != other.color.r) return color.r < other.color.r;
            if (color.g != other.color.g) return color.g < other.color.g;
            if (color.b != other.color.b) return color.b < other.color.b;
            if (color.a != other.color.a) return color.a < other.color.a;
            return text < other.text;
        }
    };

	class TextManager
	{
	private:
		Render& _render;
		FontManager& _fontManager;
        typedef std::map<TextKey, Texture*> container;
        container _textures;
	public:
		TextManager(Render& render, FontManager& fontManager);
		~TextManager();
        void ClearCache();
		Texture* GetText(const std::string& fontPath, int fontSize, const Color& color, const std::string& text);
	};
}

#endif
