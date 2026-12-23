// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef FALLOUT_MAP_VIEW_HPP
#define FALLOUT_MAP_VIEW_HPP

#include <Media/Render.hpp>
#include <Media/Vec2i.hpp>
#include <Fallout/MapReader.hpp>
#include <Fallout/LstReader.hpp>
#include <Fallout/SpriteManager.hpp>
#include <Fallout/FrmIdResolver.hpp>

namespace Fallout
{
	class MapView
	{
	private:
		Media::Vec2i _cameraPos;
		Media::Vec2i _viewportSize;
		int          _currentElevation;
		bool         _showRoofs;
		FrmIdResolver& _frmResolver;

		static Media::Vec2i TileToWorld(int tileX, int tileY);
		void DrawTileLayer(Media::Render& render, const MapLevel& level, const LstFile& tilesLst, SpriteManager& spriteManager, bool isRoof) const;
	public:
		MapView(const Media::Vec2i& viewportSize, FrmIdResolver& frmResolver);

		void SetViewportSize(const Media::Vec2i& size);
		void SetElevation(int elevation);
		int  GetElevation() const;
		void SetShowRoofs(bool show);
		bool GetShowRoofs() const;

		void MoveCamera(int dx, int dy);
		void CenterOnHex(int hexIndex);
		const Media::Vec2i& GetCameraPos() const;

		void Draw(Media::Render& render, const MapData& map, const LstFile& tilesLst, SpriteManager& spriteManager) const;

		static Media::Vec2i HexToWorld(int hexIndex);
		void DrawObjectsLayer(Media::Render& render, const MapLevel& level, const FrmIdResolver& frmResolver, SpriteManager& spriteManager) const;
		void Draw(Media::Render& render, const MapData& map, const LstFile& tilesLst, const FrmIdResolver& frmResolver, SpriteManager& spriteManager) const;

	};
}

#endif
