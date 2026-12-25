// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <fstream>
#include <Fallout/FrmReader.hpp>

using namespace Fallout;

namespace
{
	const size_t FRM_HEADER_SIZE = 62;
}

bool FrmReader::Read16BE(const std::vector<unsigned char>& buf, size_t& offset, unsigned short& outVal)
{
	if (offset + 2 > buf.size())
	{
		return false;
	}

	outVal = static_cast<unsigned short>(
		(static_cast<unsigned int>(buf[offset]) << 8) |
		static_cast<unsigned int>(buf[offset + 1]));
	offset += 2;
	return true;
}

bool FrmReader::Read16SignedBE(const std::vector<unsigned char>& buf, size_t& offset, short& outVal)
{
	unsigned short raw = 0;
	if (!Read16BE(buf, offset, raw))
	{
		return false;
	}
	outVal = static_cast<short>(raw);
	return true;
}

bool FrmReader::Read32BE(const std::vector<unsigned char>& buf, size_t& offset, unsigned int& outVal)
{
	if (offset + 4 > buf.size())
	{
		return false;
	}

	outVal = (static_cast<unsigned int>(buf[offset]) << 24) |
		(static_cast<unsigned int>(buf[offset + 1]) << 16) |
		(static_cast<unsigned int>(buf[offset + 2]) << 8) |
		static_cast<unsigned int>(buf[offset + 3]);
	offset += 4;
	return true;
}

bool FrmReader::ReadFromBuffer(const std::vector<unsigned char>& buffer, FrmSprite& outSprite)
{
	if (buffer.size() < FRM_HEADER_SIZE)
	{
		return false;
	}

	size_t offset = 0;

	if (!Read32BE(buffer, offset, outSprite.version) ||
		!Read16BE(buffer, offset, outSprite.fps) ||
		!Read16BE(buffer, offset, outSprite.actionFrame) ||
		!Read16BE(buffer, offset, outSprite.framesPerDirection))
	{
		return false;
	}

	if (outSprite.fps == 0)
	{
		outSprite.fps = 10;
	}

	for (int i = 0; i < 6; ++i)
	{
		if (!Read16SignedBE(buffer, offset, outSprite.shiftX[i]))
		{
			return false;
		}
	}

	for (int i = 0; i < 6; ++i)
	{
		if (!Read16SignedBE(buffer, offset, outSprite.shiftY[i]))
		{
			return false;
		}
	}

	unsigned int dirOffsets[6];
	for (int i = 0; i < 6; ++i)
	{
		if (!Read32BE(buffer, offset, dirOffsets[i]))
		{
			return false;
		}
	}

	unsigned int frameAreaSize = 0;
	if (!Read32BE(buffer, offset, frameAreaSize))
	{
		return false;
	}

	const size_t frameDataBase = offset;

	for (int dir = 0; dir < 6; ++dir)
	{
		outSprite.directions[dir].clear();

		if (dir > 0 && dirOffsets[dir] == dirOffsets[0])
		{
			continue;
		}

		size_t dirPos = frameDataBase + static_cast<size_t>(dirOffsets[dir]);
		if (dirPos >= buffer.size())
		{
			return false;
		}

		outSprite.directions[dir].resize(outSprite.framesPerDirection);

		for (unsigned short f = 0; f < outSprite.framesPerDirection; ++f)
		{
			FrmFrame& frame = outSprite.directions[dir][f];
			unsigned int pixelDataSize = 0;

			if (!Read16BE(buffer, dirPos, frame.width) ||
				!Read16BE(buffer, dirPos, frame.height) ||
				!Read32BE(buffer, dirPos, pixelDataSize) ||
				!Read16SignedBE(buffer, dirPos, frame.offsetX) ||
				!Read16SignedBE(buffer, dirPos, frame.offsetY))
			{
				return false;
			}

			size_t expectedBytes = static_cast<size_t>(frame.width) * static_cast<size_t>(frame.height);
			if (pixelDataSize != expectedBytes || pixelDataSize > buffer.size() - dirPos)
			{
				return false;
			}

			if (pixelDataSize > 0)
			{
				const unsigned char* src = &buffer[0] + dirPos;
				frame.indices.assign(src, src + pixelDataSize);
			}
			else
			{
				frame.indices.clear();
			}

			dirPos += pixelDataSize;
		}
	}

	return true;
}

bool FrmReader::ReadFromFile(const std::string& path, FrmSprite& outSprite)
{
	std::ifstream file(path.c_str(), std::ios::in | std::ios::binary);
	if (!file.is_open())
	{
		return false;
	}

	file.seekg(0, std::ios::end);
	std::streamoff size = file.tellg();
	if (size <= 0)
	{
		return false;
	}
	file.seekg(0, std::ios::beg);

	std::vector<unsigned char> buffer(static_cast<size_t>(size));
	file.read(reinterpret_cast<char*>(&buffer[0]), size);
	if (file.gcount() != size)
	{
		return false;
	}

	return ReadFromBuffer(buffer, outSprite);
}
