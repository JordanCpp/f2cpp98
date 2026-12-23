// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <fstream>
#include <Fallout/PalReader.hpp>

using namespace Fallout;

namespace
{
	const size_t PALETTE_COLORS_COUNT = 256;
	const size_t PALETTE_RGB_BYTES = PALETTE_COLORS_COUNT * 3;
}

Palette::Palette()
{
	for (size_t i = 0; i < PALETTE_COLORS_COUNT; ++i)
	{
		_colors[i] = Media::Color(0, 0, 0, 255);
	}
	_colors[0].a = 0;
}

const Media::Color& Palette::GetColor(unsigned char index) const
{
	return _colors[index];
}

void Palette::SetColor(unsigned char index, const Media::Color& color)
{
	_colors[index] = color;
}

bool PalReader::ReadFromBuffer(const std::vector<unsigned char>& buffer, Palette& outPalette)
{
	if (buffer.size() < PALETTE_RGB_BYTES)
	{
		return false;
	}

	for (size_t i = 0; i < PALETTE_COLORS_COUNT; ++i)
	{
		size_t offset = i * 3;

		unsigned char r6 = buffer[offset] & 0x3F;
		unsigned char g6 = buffer[offset + 1] & 0x3F;
		unsigned char b6 = buffer[offset + 2] & 0x3F;

		unsigned char r = static_cast<unsigned char>((r6 << 2) | (r6 >> 4));
		unsigned char g = static_cast<unsigned char>((g6 << 2) | (g6 >> 4));
		unsigned char b = static_cast<unsigned char>((b6 << 2) | (b6 >> 4));

		unsigned char a = (i == 0) ? 0 : 255;

		outPalette.SetColor(static_cast<unsigned char>(i), Media::Color(r, g, b, a));
	}

	return true;
}

bool PalReader::ReadFromFile(const std::string& path, Palette& outPalette)
{
	std::ifstream file(path.c_str(), std::ios::in | std::ios::binary);
	if (!file.is_open())
	{
		return false;
	}

	std::vector<unsigned char> buffer(PALETTE_RGB_BYTES);
	file.read(reinterpret_cast<char*>(&buffer[0]), PALETTE_RGB_BYTES);
	if (static_cast<size_t>(file.gcount()) != PALETTE_RGB_BYTES)
	{
		return false;
	}

	return ReadFromBuffer(buffer, outPalette);
}
