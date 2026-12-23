// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <sstream>
#include <Fallout/LstReader.hpp>

using namespace Fallout;

namespace
{
	const std::string EMPTY_STRING;
}

void LstFile::Clear()
{
	_entries.clear();
}

void LstFile::AddEntry(const std::string& entry)
{
	_entries.push_back(entry);
}

size_t LstFile::Count() const
{
	return _entries.size();
}

const std::string& LstFile::GetEntry(size_t index) const
{
	if (index >= _entries.size())
	{
		return EMPTY_STRING;
	}
	return _entries[index];
}

bool LstFile::IsValidIndex(size_t index) const
{
	return index < _entries.size() && !_entries[index].empty();
}

std::string LstReader::CleanLine(const std::string& rawLine, bool stripCommaArgs)
{
	std::string line = rawLine;

	size_t commentPos = line.find(';');
	if (commentPos != std::string::npos)
	{
		line.erase(commentPos);
	}

	if (stripCommaArgs)
	{
		size_t commaPos = line.find(',');
		if (commaPos != std::string::npos)
		{
			line.erase(commaPos);
		}
	}

	const char* whitespace = " \t\r\n";
	size_t start = line.find_first_not_of(whitespace);
	if (start == std::string::npos)
	{
		return "";
	}

	size_t end = line.find_last_not_of(whitespace);
	return line.substr(start, end - start + 1);
}

bool LstReader::ReadFromBuffer(const std::vector<unsigned char>& buffer, LstFile& outLst, bool stripCommaArgs)
{
	outLst.Clear();

	if (buffer.empty())
	{
		return false;
	}

	std::string content(reinterpret_cast<const char*>(&buffer[0]), buffer.size());
	std::istringstream stream(content);
	std::string rawLine;

	while (std::getline(stream, rawLine))
	{
		std::string cleaned = CleanLine(rawLine, stripCommaArgs);

		outLst.AddEntry(cleaned);
	}

	while (outLst.Count() > 0 && outLst.GetEntry(outLst.Count() - 1).empty())
	{
		break;
	}

	return outLst.Count() > 0;
}
