// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <cctype>
#include <fstream>
#include <zlib.h>
#include <Fallout/DatManager.hpp>

namespace Fallout
{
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
		return result;
	}

	bool DatManager::AddArchive(const std::string& datPath)
	{
		DatReader reader;
		if (!reader.Open(datPath))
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

		std::ifstream file(entry.datPath.c_str(), std::ios::in | std::ios::binary);
		if (!file.is_open())
		{
			return false;
		}

		file.seekg(static_cast<std::streamoff>(entry.offset), std::ios::beg);
		if (!file.good())
		{
			return false;
		}

		if (entry.type == 0)
		{
			outBuffer.resize(entry.realSize);
			if (entry.realSize > 0)
			{
				file.read(reinterpret_cast<char*>(&outBuffer[0]), entry.realSize);
				if (static_cast<unsigned int>(file.gcount()) != entry.realSize)
				{
					return false;
				}
			}
			return true;
		}
		else if (entry.type == 1)
		{
			std::vector<unsigned char> packedBuffer(entry.packedSize);
			if (entry.packedSize > 0)
			{
				file.read(reinterpret_cast<char*>(&packedBuffer[0]), entry.packedSize);
				if (static_cast<unsigned int>(file.gcount()) != entry.packedSize)
				{
					return false;
				}
			}

			outBuffer.resize(entry.realSize);
			if (entry.realSize > 0)
			{
				uLongf destLen = static_cast<uLongf>(entry.realSize);
				int res = uncompress(&outBuffer[0], &destLen, &packedBuffer[0], static_cast<uLong>(entry.packedSize));
				if (res != Z_OK || destLen != static_cast<uLongf>(entry.realSize))
				{
					return false;
				}
			}
			return true;
		}

		return false;
	}
}
