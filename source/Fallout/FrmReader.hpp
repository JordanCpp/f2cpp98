// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef FALLOUT_FRM_READER_HPP
#define FALLOUT_FRM_READER_HPP

#include <string>
#include <vector>

namespace Fallout
{
	struct FrmFrame
	{
		unsigned short             width;
		unsigned short             height;
		short                      offsetX;
		short                      offsetY;
		std::vector<unsigned char> indices;
	};

	struct FrmSprite
	{
		unsigned int               version;
		unsigned short             fps;
		unsigned short             actionFrame;
		unsigned short             framesPerDirection;
		short                      shiftX[6];
		short                      shiftY[6];
		std::vector<FrmFrame>      directions[6];
	};

	class FrmReader
	{
	private:
		 bool Read16BE(const std::vector<unsigned char>& buf, size_t& offset, unsigned short& outVal);
		 bool Read16SignedBE(const std::vector<unsigned char>& buf, size_t& offset, short& outVal);
		 bool Read32BE(const std::vector<unsigned char>& buf, size_t& offset, unsigned int& outVal);
	public:
		 bool ReadFromBuffer(const std::vector<unsigned char>& buffer, FrmSprite& outSprite);
		 bool ReadFromFile(const std::string& path, FrmSprite& outSprite);
	};
}

#endif
