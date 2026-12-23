// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef FALLOUT_LST_READER_HPP
#define FALLOUT_LST_READER_HPP

#include <string>
#include <vector>

namespace Fallout
{
	class LstFile
	{
	private:
		std::vector<std::string> _entries;
	public:
		void Clear();
		void AddEntry(const std::string& entry);
		size_t Count() const;
		const std::string& GetEntry(size_t index) const;
		bool IsValidIndex(size_t index) const;
	};

	class LstReader
	{
	private:
		static std::string CleanLine(const std::string& rawLine, bool stripCommaArgs);
	public:
		static bool ReadFromBuffer(const std::vector<unsigned char>& buffer, LstFile& outLst, bool stripCommaArgs = true);
	};
}

#endif
