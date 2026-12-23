// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef FALLOUT_DAT_MANAGER_HPP
#define FALLOUT_DAT_MANAGER_HPP

#include <map>
#include <string>
#include <vector>
#include <Fallout/DatReader.hpp>

namespace Fallout
{
	class DatManager
	{
	private:
		typedef std::map<std::string, DirEntry> FileMap;
		FileMap _files;

		static std::string NormalizePath(const std::string& path);
	public:
		bool AddArchive(const std::string& datPath);
		bool HasFile(const std::string& virtualPath) const;
		bool ReadFile(const std::string& virtualPath, std::vector<unsigned char>& outBuffer) const;
	};
}

#endif

