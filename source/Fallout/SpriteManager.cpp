// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <cctype>
#include <Fallout/SpriteManager.hpp>

using namespace Fallout;

Media::Texture* BuildTexture(Media::Render& render, const FrmFrame& frame, const Palette& palette);

Media::Texture* BuildTexture(Media::Render& render, const FrmFrame& frame, const Palette& palette)
{
	size_t pixelCount = static_cast<size_t>(frame.width) * static_cast<size_t>(frame.height);
	if (pixelCount == 0 || frame.indices.size() < pixelCount)
	{
		return NULL;
	}

	std::vector<unsigned char> rgba(pixelCount * 4);

	for (size_t i = 0; i < pixelCount; ++i)
	{
		const Media::Color& col = palette.GetColor(frame.indices[i]);
		size_t dst = i * 4;
		rgba[dst] = col.r;
		rgba[dst + 1] = col.g;
		rgba[dst + 2] = col.b;
		rgba[dst + 3] = col.a;
	}

	return new Media::Texture(render, Media::Vec2i(frame.width, frame.height), 4, &rgba[0]);
}

Sprite::Sprite(Media::Render& render, const FrmSprite& frm, const Palette& palette) :
	_fps(frm.fps),
	_actionFrame(frm.actionFrame)
{
	for (int dir = 0; dir < 6; ++dir)
	{
		_shiftX[dir] = frm.shiftX[dir];
		_shiftY[dir] = frm.shiftY[dir];

		size_t count = frm.directions[dir].size();
		_directions[dir].resize(count);

		for (size_t f = 0; f < count; ++f)
		{
			const FrmFrame& srcFrame = frm.directions[dir][f];
			_directions[dir][f].offsetX = srcFrame.offsetX;
			_directions[dir][f].offsetY = srcFrame.offsetY;
			_directions[dir][f].texture = BuildTexture(render, srcFrame, palette);
		}
	}
}

Sprite::~Sprite()
{
	for (int dir = 0; dir < 6; ++dir)
	{
		for (size_t f = 0; f < _directions[dir].size(); ++f)
		{
			delete _directions[dir][f].texture;
			_directions[dir][f].texture = NULL;
		}
		_directions[dir].clear();
	}
}

unsigned short Sprite::GetFps() const
{
	return _fps;
}

unsigned short Sprite::GetActionFrame() const
{
	return _actionFrame;
}

short Sprite::GetShiftX(int dir) const
{
	if (dir < 0 || dir >= 6) return 0;
	return _shiftX[dir];
}

short Sprite::GetShiftY(int dir) const
{
	if (dir < 0 || dir >= 6) return 0;
	return _shiftY[dir];
}

size_t Sprite::GetFrameCount(int dir) const
{
	if (dir < 0 || dir >= 6) return 0;
	return _directions[dir].size();
}

const SpriteFrame* Sprite::GetFrame(int dir, size_t frameIndex) const
{
	if (dir < 0 || dir >= 6)
	{
		return NULL;
	}

	if (_directions[dir].empty() && dir > 0)
	{
		dir = 0;
	}

	if (frameIndex >= _directions[dir].size())
	{
		return NULL;
	}

	return &_directions[dir][frameIndex];
}

std::string SpriteManager::NormalizeKey(const std::string& path)
{
	std::string result = path;
	for (size_t i = 0; i < result.size(); ++i)
	{
		if (result[i] == '\\')
		{
			result[i] = '/';
		}
		else
		{
			result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i])));
		}
	}
	return result;
}

SpriteManager::SpriteManager(Media::Render& render, const DatManager& datManager, const Palette& palette, FrmReader& frmReader) :
	_render(render),
	_datManager(datManager),
	_palette(palette),
	_frmReader(frmReader)
{
}

SpriteManager::~SpriteManager()
{
	ClearCache();
}

void SpriteManager::ClearCache()
{
	for (SpriteCache::iterator it = _sprites.begin(); it != _sprites.end(); ++it)
	{
		delete it->second;
	}
	_sprites.clear();
}

const Sprite* SpriteManager::GetSprite(const std::string& virtualPath)
{
	std::string key = NormalizeKey(virtualPath);

	SpriteCache::iterator it = _sprites.find(key);
	if (it != _sprites.end())
	{
		return it->second;
	}

	std::vector<unsigned char> frmBuf;
	if (!_datManager.ReadFile(key, frmBuf))
	{
		return NULL;
	}

	FrmSprite frmData;
	if (!_frmReader.ReadFromBuffer(frmBuf, frmData))
	{
		return NULL;
	}

	Sprite* sprite = new Sprite(_render, frmData, _palette);
	_sprites.insert(std::make_pair(key, sprite));
	return sprite;
}
