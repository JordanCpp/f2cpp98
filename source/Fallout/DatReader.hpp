// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef FALLOUT_DAT_READER_HPP
#define FALLOUT_DAT_READER_HPP

#include <string>
#include <fstream>

namespace Fallout
{
	struct DirEntry
	{
		std::string   datPath;
		std::string   filename;
		unsigned char type;
		unsigned int  realSize;
		unsigned int  packedSize;
		unsigned int  offset;
	};

	class DatReader
	{
	private:
		std::ifstream _stream;
		std::string   _datPath;
		unsigned int  _filesTotal;
		unsigned int  _currentIndex;

		DatReader(const DatReader&);
		DatReader& operator=(const DatReader&);
		bool Read32LE(unsigned int& outVal);
	public:
		DatReader();
		~DatReader();
		bool Open(const std::string& path);
		void Close();
		bool Next(DirEntry& outEntry);
	};
}

#endif
