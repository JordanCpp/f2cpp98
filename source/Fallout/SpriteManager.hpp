// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef FALLOUT_SPRITE_MANAGER_HPP
#define FALLOUT_SPRITE_MANAGER_HPP

#include <map>
#include <string>
#include <vector>
#include <Media/Render.hpp>
#include <Media/Texture.hpp>
#include <Fallout/DatManager.hpp>
#include <Fallout/PalReader.hpp>
#include <Fallout/FrmReader.hpp>

namespace Fallout
{
	struct SpriteFrame
	{
		Media::Texture* texture;
		short           offsetX;
		short           offsetY;

		SpriteFrame() : texture(NULL), offsetX(0), offsetY(0) {}
	};

	class Sprite
	{
	private:
		unsigned short           _fps;
		unsigned short           _actionFrame;
		short                    _shiftX[6];
		short                    _shiftY[6];
		std::vector<SpriteFrame> _directions[6];

		Sprite(const Sprite&);
		Sprite& operator=(const Sprite&);
	public:
		Sprite(Media::Render& render, const FrmSprite& frm, const Palette& palette);
		~Sprite();

		unsigned short GetFps() const;
		unsigned short GetActionFrame() const;
		short GetShiftX(int dir) const;
		short GetShiftY(int dir) const;
		size_t GetFrameCount(int dir) const;
		const SpriteFrame* GetFrame(int dir, size_t frameIndex) const;
	};

	class SpriteManager
	{
	private:
		Media::Render& _render;
		const DatManager& _datManager;
		const Palette& _palette;
		FrmReader& _frmReader;

		typedef std::map<std::string, Sprite*> SpriteCache;
		SpriteCache _sprites;

		SpriteManager(const SpriteManager&);
		SpriteManager& operator=(const SpriteManager&);
		static std::string NormalizeKey(const std::string& path);
	public:
		SpriteManager(Media::Render& render, const DatManager& datManager, const Palette& palette, FrmReader& frmReader);
		~SpriteManager();

		void ClearCache();
		const Sprite* GetSprite(const std::string& virtualPath);
	};
}

#endif
