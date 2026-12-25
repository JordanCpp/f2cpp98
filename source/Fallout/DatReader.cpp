// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <vector>
#include <Fallout/DatReader.hpp>

using namespace Fallout;

const unsigned int MAX_FILENAME_LENGTH = 1024;
const unsigned int MAX_FILES_COUNT = 500000;

bool DatReader::Read32LE(unsigned int& outVal)
{
	unsigned char buf[4];
	_stream.read(reinterpret_cast<char*>(buf), 4);
	if (_stream.gcount() != 4)
	{
		return false;
	}

	outVal = static_cast<unsigned int>(buf[0]) |
		(static_cast<unsigned int>(buf[1]) << 8) |
		(static_cast<unsigned int>(buf[2]) << 16) |
		(static_cast<unsigned int>(buf[3]) << 24);

	return true;
}

DatReader::DatReader() :
	_filesTotal(0),
	_currentIndex(0)
{
}

DatReader::~DatReader()
{
	Close();
}

void DatReader::Close()
{
	if (_stream.is_open())
	{
		_stream.close();
	}
	_stream.clear();
	_filesTotal = 0;
	_currentIndex = 0;
}

bool DatReader::Open(const std::string& path)
{
	Close();

	_stream.open(path.c_str(), std::ios::in | std::ios::binary);
	if (!_stream.is_open())
	{
		return false;
	}

	_datPath = path;

	_stream.seekg(-8, std::ios::end);
	if (!_stream.good())
	{
		Close();
		return false;
	}

	std::streamoff actualFileSize = _stream.tellg() + static_cast<std::streamoff>(8);

	unsigned int treeSize = 0;
	unsigned int dataSize = 0;
	if (!Read32LE(treeSize) || !Read32LE(dataSize))
	{
		Close();
		return false;
	}

	if (static_cast<std::streamoff>(dataSize) != actualFileSize)
	{
		Close();
		return false;
	}

	std::streamoff dirBlockOffset = actualFileSize - static_cast<std::streamoff>(treeSize) - 8;
	if (dirBlockOffset < 0)
	{
		Close();
		return false;
	}

	_stream.seekg(dirBlockOffset, std::ios::beg);
	if (!_stream.good())
	{
		Close();
		return false;
	}

	if (!Read32LE(_filesTotal) || _filesTotal > MAX_FILES_COUNT)
	{
		Close();
		return false;
	}

	_currentIndex = 0;
	return true;
}

bool DatReader::Next(DirEntry& outEntry)
{
	if (!_stream.is_open() || _currentIndex >= _filesTotal)
	{
		return false;
	}

	unsigned int filenameSize = 0;
	if (!Read32LE(filenameSize) || filenameSize > MAX_FILENAME_LENGTH)
	{
		_currentIndex = _filesTotal;
		return false;
	}

	if (filenameSize > 0)
	{
		std::vector<char> nameBuf(filenameSize);
		const std::streamsize bytesToRead = static_cast<std::streamsize>(filenameSize);
		_stream.read(&nameBuf[0], bytesToRead);

		if (_stream.gcount() != bytesToRead)
		{
			_currentIndex = _filesTotal;
			return false;
		}

		outEntry.filename.assign(&nameBuf[0], filenameSize);
	}
	else
	{
		outEntry.filename.clear();
	}

	char typeByte = 0;
	_stream.read(&typeByte, 1);
	if (_stream.gcount() != 1)
	{
		_currentIndex = _filesTotal;
		return false;
	}

	outEntry.type = static_cast<unsigned char>(typeByte);

	if (!Read32LE(outEntry.realSize) || !Read32LE(outEntry.packedSize) || !Read32LE(outEntry.offset))
	{
		_currentIndex = _filesTotal;
		return false;
	}

	outEntry.datPath = _datPath;
	++_currentIndex;
	return true;
}
