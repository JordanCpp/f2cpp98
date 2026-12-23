// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef FALLOUT_DAT_MANAGER_HPP
#define FALLOUT_DAT_MANAGER_HPP

#include <map>
#include <string>
#include <vector>
#include <fstream>
#include <Fallout/DatReader.hpp>

namespace Fallout
{
	class DatManager
	{
	private:
		typedef std::map<std::string, DirEntry> FileMap;
		typedef std::map<std::string, std::ifstream*> ArchiveMap;

		FileMap            _files;
		mutable ArchiveMap _archives;

		DatManager(const DatManager&);
		DatManager& operator=(const DatManager&);

		static std::string NormalizePath(const std::string& path);
		std::ifstream* GetArchiveStream(const std::string& datPath) const;
	public:
		DatManager();
		~DatManager();
		void Clear();
		bool AddArchive(const std::string& datPath);
		bool HasFile(const std::string& virtualPath) const;
		bool ReadFile(const std::string& virtualPath, std::vector<unsigned char>& outBuffer) const;
		void GetFilesByExtension(const std::string& ext, std::vector<std::string>& outFiles) const;
	};
}

#endif
