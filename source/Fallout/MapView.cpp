// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <Fallout/MapView.hpp>
#include <algorithm>

using namespace Fallout;

const int MAP_WIDTH = 100;
const int MAP_HEIGHT = 100;
const int TILE_WIDTH = 80;
const int TILE_HEIGHT = 36;
const int ROOF_OFFSET_Y = 96;
const int CULL_MARGIN = 256;

struct ObjectDepthSort
{
	bool operator()(const Fallout::MapObject* a, const Fallout::MapObject* b) const
	{
		if (a->hexPosition != b->hexPosition)
		{
			return a->hexPosition < b->hexPosition;
		}

		bool aFlat = (a->flags & 0x00000010) != 0;
		bool bFlat = (b->flags & 0x00000010) != 0;
		if (aFlat != bFlat)
		{
			return aFlat;
		}
		return a->offsetY < b->offsetY;
	}
};

MapView::MapView(const Media::Vec2i& viewportSize, FrmIdResolver& frmResolver) :
	_cameraPos(0, 0),
	_viewportSize(viewportSize),
	_currentElevation(0),
	_showRoofs(true),
	_frmResolver(frmResolver)
{
}

void MapView::SetViewportSize(const Media::Vec2i& size)
{
	_viewportSize = size;
}

void MapView::SetElevation(int elevation)
{
	if (elevation >= 0 && elevation < 3)
	{
		_currentElevation = elevation;
	}
}

int MapView::GetElevation() const
{
	return _currentElevation;
}

void MapView::SetShowRoofs(bool show)
{
	_showRoofs = show;
}

bool MapView::GetShowRoofs() const
{
	return _showRoofs;
}

void MapView::MoveCamera(int dx, int dy)
{
	_cameraPos.x += dx;
	_cameraPos.y += dy;
}

Media::Vec2i MapView::TileToWorld(int tileX, int tileY)
{
	int wx = tileY * 32 - tileX * 48;
	int wy = tileY * 24 + tileX * 12;
	return Media::Vec2i(wx, wy);
}

void MapView::CenterOnHex(int hexIndex)
{
	if (hexIndex < 0 || hexIndex >= 40000)
	{
		return;
	}

	int hexX = hexIndex % 200;
	int hexY = hexIndex / 200;

	int tileX = hexX / 2;
	int tileY = hexY / 2;

	Media::Vec2i worldPos = TileToWorld(tileX, tileY);
	_cameraPos.x = worldPos.x + (TILE_WIDTH / 2) - (_viewportSize.x / 2);
	_cameraPos.y = worldPos.y + (TILE_HEIGHT / 2) - (_viewportSize.y / 2);
}

const Media::Vec2i& MapView::GetCameraPos() const
{
	return _cameraPos;
}

void MapView::DrawTileLayer(Media::Render& render, const MapLevel& level, const LstFile& tilesLst, SpriteManager& spriteManager, bool isRoof) const
{
	const int offsetY = isRoof ? -ROOF_OFFSET_Y : 0;

	for (int ty = 0; ty < MAP_HEIGHT; ++ty)
	{
		for (int tx = 0; tx < MAP_WIDTH; ++tx)
		{
			size_t idx = static_cast<size_t>(ty * MAP_WIDTH + tx);
			unsigned short tileId = isRoof ? level.tiles[idx].roofId : level.tiles[idx].floorId;

			if (tileId <= 1 || !tilesLst.IsValidIndex(tileId))
			{
				continue;
			}

			Media::Vec2i worldPos = TileToWorld(tx, ty);
			int baseX = worldPos.x - _cameraPos.x;
			int baseY = worldPos.y - _cameraPos.y + offsetY;

			if (baseX + CULL_MARGIN < 0 || baseX - CULL_MARGIN > _viewportSize.x ||
				baseY + CULL_MARGIN < 0 || baseY - CULL_MARGIN > _viewportSize.y)
			{
				continue;
			}

			const Sprite* sprite = spriteManager.GetSprite("art/tiles/" + tilesLst.GetEntry(tileId));
			if (!sprite)
			{
				continue;
			}

			const SpriteFrame* frame = sprite->GetFrame(0, 0);
			if (!frame || !frame->texture)
			{
				continue;
			}

			int drawX = baseX + frame->offsetX;
			int drawY = baseY + frame->offsetY;
			const Media::Vec2i& texSize = frame->texture->Size();

			if (drawX + texSize.x < 0 || drawX > _viewportSize.x ||
				drawY + texSize.y < 0 || drawY > _viewportSize.y)
			{
				continue;
			}

			render.Draw(frame->texture, Media::Vec2i(drawX, drawY));
		}
	}
}

Media::Vec2i MapView::HexToWorld(int hexIndex)
{
	if (hexIndex < 0 || hexIndex >= 40000)
	{
		return Media::Vec2i(0, 0);
	}

	int hexX = hexIndex % 200;
	int hexY = hexIndex / 200;

	int tileX = hexX / 2;
	int tileY = hexY / 2;

	Media::Vec2i base = TileToWorld(tileX, tileY);

	int subX = hexX % 2;
	int subY = hexY % 2;

	int dx = 48 - subX * 32 + subY * 16;
	int dy = 12 + subX * 6 + subY * 12;

	return Media::Vec2i(base.x + dx, base.y + dy);
}


void MapView::DrawObjectsLayer(Media::Render& render, const MapLevel& level, const FrmIdResolver& frmResolver, SpriteManager& spriteManager) const
{
	std::vector<const MapObject*> sortedObjects;
	sortedObjects.reserve(level.objects.size());

	for (size_t i = 0; i < level.objects.size(); ++i)
	{
		const MapObject& obj = level.objects[i];

		if (obj.hexPosition < 0 || (obj.flags & 0x00000001) != 0)
		{
			continue;
		}
		if (obj.GetType() == ObjTypeMisc && obj.GetProtoIndex() >= 16 && obj.GetProtoIndex() <= 23)
		{
			continue;
		}

		sortedObjects.push_back(&obj);
	}

	std::sort(sortedObjects.begin(), sortedObjects.end(), ObjectDepthSort());

	for (size_t i = 0; i < sortedObjects.size(); ++i)
	{
		const MapObject& obj = *sortedObjects[i];

		std::string frmPath = frmResolver.ResolvePath(obj.fid);
		if (frmPath.empty())
		{
			continue;
		}

		const Sprite* sprite = spriteManager.GetSprite(frmPath);
		if (!sprite)
		{
			continue;
		}

		int dir = obj.direction;
		if (dir < 0 || dir >= 6)
		{
			dir = 0;
		}

		size_t frameCount = sprite->GetFrameCount(dir);
		if (frameCount == 0)
		{
			dir = 0;
			frameCount = sprite->GetFrameCount(0);
			if (frameCount == 0)
			{
				continue;
			}
		}

		size_t frameIdx = static_cast<size_t>(obj.frameIndex >= 0 ? obj.frameIndex : 0) % frameCount;
		const SpriteFrame* frame = sprite->GetFrame(dir, frameIdx);
		if (!frame || !frame->texture)
		{
			continue;
		}

		Media::Vec2i hexWorld = HexToWorld(obj.hexPosition);
		const Media::Vec2i& texSize = frame->texture->Size();

		int drawX = hexWorld.x - _cameraPos.x - (texSize.x / 2) + sprite->GetShiftX(dir) + frame->offsetX + obj.offsetX;
		int drawY = hexWorld.y - _cameraPos.y - texSize.y + sprite->GetShiftY(dir) + frame->offsetY + obj.offsetY;

		if (drawX + texSize.x < 0 || drawX > _viewportSize.x ||
			drawY + texSize.y < 0 || drawY > _viewportSize.y)
		{
			continue;
		}

		render.Draw(frame->texture, Media::Vec2i(drawX, drawY));
	}
}

void MapView::Draw(Media::Render& render, const MapData& map, const LstFile& tilesLst, SpriteManager& spriteManager) const
{
	if (_currentElevation < 0 || _currentElevation >= 3)
	{
		return;
	}

	const MapLevel& level = map.levels[_currentElevation];
	if (!level.exists || level.tiles.size() < static_cast<size_t>(MAP_WIDTH * MAP_HEIGHT))
	{
		return;
	}

	DrawTileLayer(render, level, tilesLst, spriteManager, false);

	DrawTileLayer(render, level, tilesLst, spriteManager, false);
	DrawObjectsLayer(render, level, _frmResolver, spriteManager);

	if (_showRoofs)
	{
		DrawTileLayer(render, level, tilesLst, spriteManager, true);
	}

	if (_showRoofs)
	{
		DrawTileLayer(render, level, tilesLst, spriteManager, true);
	}
}
