// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef FALLOUT_PAL_READER_HPP
#define FALLOUT_PAL_READER_HPP

#include <string>
#include <vector>
#include <Media/Color.hpp>

namespace Fallout
{
	class Palette
	{
	private:
		Media::Color _colors[256];
	public:
		Palette();
		const Media::Color& GetColor(unsigned char index) const;
		void SetColor(unsigned char index, const Media::Color& color);
	};

	class PalReader
	{
	public:
		static bool ReadFromBuffer(const std::vector<unsigned char>& buffer, Palette& outPalette);
		static bool ReadFromFile(const std::string& path, Palette& outPalette);
	};
}

#endif
