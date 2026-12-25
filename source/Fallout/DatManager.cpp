// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <cctype>
#include <limits>
#include <zlib.h>
#include <Fallout/DatManager.hpp>

using namespace Fallout;

bool ReadDiskFile(const std::string& diskPath, std::vector<unsigned char>& outBuffer);

bool ReadDiskFile(const std::string& diskPath, std::vector<unsigned char>& outBuffer)
{
	std::ifstream file(diskPath.c_str(), std::ios::in | std::ios::binary);
	if (!file.is_open())
	{
		return false;
	}

	file.seekg(0, std::ios::end);
	std::streamoff size = file.tellg();
	if (size < 0)
	{
		return false;
	}

	file.seekg(0, std::ios::beg);
	outBuffer.resize(static_cast<size_t>(size));

	if (size > 0)
	{
		file.read(reinterpret_cast<char*>(&outBuffer[0]), size);
		if (file.gcount() != size)
		{
			return false;
		}
	}

	return true;
}

DatManager::DatManager()
{
}

DatManager::~DatManager()
{
	Clear();
}

void DatManager::Clear()
{
	for (ArchiveMap::iterator it = _archives.begin(); it != _archives.end(); ++it)
	{
		if (it->second)
		{
			if (it->second->is_open())
			{
				it->second->close();
			}
			delete it->second;
		}
	}
	_archives.clear();
	_files.clear();
}

std::ifstream* DatManager::GetArchiveStream(const std::string& datPath) const
{
	ArchiveMap::iterator it = _archives.find(datPath);
	if (it != _archives.end())
	{
		it->second->clear();
		return it->second;
	}

	std::ifstream* stream = new std::ifstream(datPath.c_str(), std::ios::in | std::ios::binary);
	if (!stream->is_open())
	{
		delete stream;
		return NULL;
	}

	_archives.insert(std::make_pair(datPath, stream));
	return stream;
}

std::string DatManager::NormalizePath(const std::string& path)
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

	const std::string badPrefix = "art/tiles /";
	if (result.compare(0, badPrefix.size(), badPrefix) == 0)
	{
		result.erase(9, 1);
	}

	return result;
}

bool DatManager::AddArchive(const std::string& datPath)
{
	DatReader reader;
	if (!reader.Open(datPath))
	{
		return false;
	}

	if (!GetArchiveStream(datPath))
	{
		return false;
	}

	DirEntry entry;
	while (reader.Next(entry))
	{
		std::string key = NormalizePath(entry.filename);
		_files[key] = entry;
	}

	return true;
}

bool DatManager::HasFile(const std::string& virtualPath) const
{
	std::string normPath = NormalizePath(virtualPath);

	std::string diskPath = "data/" + normPath;
	std::ifstream diskFile(diskPath.c_str(), std::ios::in | std::ios::binary);
	if (diskFile.is_open())
	{
		return true;
	}

	return _files.find(normPath) != _files.end();
}

bool DatManager::ReadFile(const std::string& virtualPath, std::vector<unsigned char>& outBuffer) const
{
	std::string normPath = NormalizePath(virtualPath);

	if (ReadDiskFile("data/" + normPath, outBuffer))
	{
		return true;
	}

	FileMap::const_iterator it = _files.find(normPath);
	if (it == _files.end())
	{
		return false;
	}

	const DirEntry& entry = it->second;

	std::ifstream* file = GetArchiveStream(entry.datPath);
	if (!file)
	{
		return false;
	}

	const std::streamoff streamOffset = static_cast<std::streamoff>(entry.offset);
	if (streamOffset < 0)
	{
		return false;
	}

	file->seekg(streamOffset, std::ios::beg);
	if (!file->good())
	{
		return false;
	}

	const unsigned int maxStreamSize = static_cast<unsigned int>(std::numeric_limits<std::streamsize>::max());

	if (entry.type == 0)
	{
		if (entry.realSize > maxStreamSize)
		{
			return false;
		}

		outBuffer.resize(entry.realSize);
		if (entry.realSize > 0)
		{
			const std::streamsize bytesToRead = static_cast<std::streamsize>(entry.realSize);
			file->read(reinterpret_cast<char*>(&outBuffer[0]), bytesToRead);
			if (file->gcount() != bytesToRead)
			{
				return false;
			}
		}
		return true;
	}
	else if (entry.type == 1)
	{
		if (entry.packedSize > maxStreamSize)
		{
			return false;
		}

		if (entry.realSize == 0)
		{
			outBuffer.clear();
			return true;
		}

		if (entry.packedSize == 0)
		{
			return false;
		}

		std::vector<unsigned char> packedBuffer(entry.packedSize);
		const std::streamsize packedBytesToRead = static_cast<std::streamsize>(entry.packedSize);
		file->read(reinterpret_cast<char*>(&packedBuffer[0]), packedBytesToRead);
		if (file->gcount() != packedBytesToRead)
		{
			return false;
		}

		outBuffer.resize(entry.realSize);
		uLongf destLen = static_cast<uLongf>(entry.realSize);
		int res = uncompress(&outBuffer[0], &destLen, &packedBuffer[0], static_cast<uLong>(entry.packedSize));
		if (res != Z_OK || destLen != static_cast<uLongf>(entry.realSize))
		{
			return false;
		}
		return true;
	}

	return false;
}

void DatManager::GetFilesByExtension(const std::string& ext, std::vector<std::string>& outFiles) const
{
	outFiles.clear();
	std::string normExt = NormalizePath(ext);

	for (FileMap::const_iterator it = _files.begin(); it != _files.end(); ++it)
	{
		const std::string& path = it->first;
		if (path.size() >= normExt.size() &&
			path.compare(path.size() - normExt.size(), normExt.size(), normExt) == 0)
		{
			outFiles.push_back(path);
		}
	}
}
