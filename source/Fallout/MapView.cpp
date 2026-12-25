// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <algorithm>
#include <vector>
#include <Fallout/MapView.hpp>

using namespace Fallout;

namespace
{
	const int MAP_WIDTH = 100;
	const int MAP_HEIGHT = 100;
	const int TILE_WIDTH = 80;
	const int TILE_HEIGHT = 36;
	const int ROOF_OFFSET_Y = 96;
	const int TILE_CULL_PADDING = 3;
	const int OBJ_CULL_MARGIN = 512;

	int ClampInt(int value, int minVal, int maxVal)
	{
		if (value < minVal) return minVal;
		if (value > maxVal) return maxVal;
		return value;
	}

	int GetObjectDrawPriority(const MapObject& obj)
	{
		if ((obj.flags & 0x00000010) != 0) // Flat flag
		{
			return 0;
		}
		if (obj.GetType() == ObjTypeItem)
		{
			return 1;
		}
		return 2;
	}

	struct VisibleObject
	{
		const MapObject* obj;
		int hexPos;
		int priority;

		bool operator<(const VisibleObject& other) const
		{
			if (hexPos != other.hexPos)
			{
				return hexPos < other.hexPos;
			}
			return priority < other.priority;
		}
	};
}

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

Media::Vec2i MapView::WorldToTile(int worldX, int worldY)
{
	int tx = (32 * worldY - 24 * worldX) / 1536;
	int ty = (12 * worldX + 48 * worldY) / 1536;
	return Media::Vec2i(tx, ty);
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

	int worldLeft = _cameraPos.x;
	int worldRight = _cameraPos.x + _viewportSize.x;
	int worldTop = _cameraPos.y - offsetY;
	int worldBottom = _cameraPos.y + _viewportSize.y - offsetY;

	Media::Vec2i c0 = WorldToTile(worldLeft, worldTop);
	Media::Vec2i c1 = WorldToTile(worldRight, worldTop);
	Media::Vec2i c2 = WorldToTile(worldLeft, worldBottom);
	Media::Vec2i c3 = WorldToTile(worldRight, worldBottom);

	int minTx = std::min(std::min(c0.x, c1.x), std::min(c2.x, c3.x)) - TILE_CULL_PADDING;
	int maxTx = std::max(std::max(c0.x, c1.x), std::max(c2.x, c3.x)) + TILE_CULL_PADDING;
	int minTy = std::min(std::min(c0.y, c1.y), std::min(c2.y, c3.y)) - TILE_CULL_PADDING;
	int maxTy = std::max(std::max(c0.y, c1.y), std::max(c2.y, c3.y)) + TILE_CULL_PADDING;

	minTx = ClampInt(minTx, 0, MAP_WIDTH - 1);
	maxTx = ClampInt(maxTx, 0, MAP_WIDTH - 1);
	minTy = ClampInt(minTy, 0, MAP_HEIGHT - 1);
	maxTy = ClampInt(maxTy, 0, MAP_HEIGHT - 1);

	for (int ty = minTy; ty <= maxTy; ++ty)
	{
		for (int tx = minTx; tx <= maxTx; ++tx)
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
	std::vector<VisibleObject> visibleObjects;
	visibleObjects.reserve(256);

	for (size_t i = 0; i < level.objects.size(); ++i)
	{
		const MapObject& obj = level.objects[i];

		if (obj.hexPosition < 0 || obj.hexPosition >= 40000 || (obj.flags & 0x00000001) != 0)
		{
			continue;
		}
		if (obj.GetType() == ObjTypeMisc && obj.GetProtoIndex() >= 16 && obj.GetProtoIndex() <= 23)
		{
			continue;
		}

		Media::Vec2i hexWorld = HexToWorld(obj.hexPosition);
		int approxX = hexWorld.x - _cameraPos.x;
		int approxY = hexWorld.y - _cameraPos.y;

		if (approxX + OBJ_CULL_MARGIN < 0 || approxX - OBJ_CULL_MARGIN > _viewportSize.x ||
			approxY + OBJ_CULL_MARGIN < 0 || approxY - OBJ_CULL_MARGIN > _viewportSize.y)
		{
			continue;
		}

		VisibleObject vo;
		vo.obj = &obj;
		vo.hexPos = obj.hexPosition;
		vo.priority = GetObjectDrawPriority(obj);
		visibleObjects.push_back(vo);
	}

	std::sort(visibleObjects.begin(), visibleObjects.end());

	for (size_t i = 0; i < visibleObjects.size(); ++i)
	{
		const MapObject& obj = *visibleObjects[i].obj;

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
	DrawObjectsLayer(render, level, _frmResolver, spriteManager);

	if (_showRoofs)
	{
		DrawTileLayer(render, level, tilesLst, spriteManager, true);
	}
}
