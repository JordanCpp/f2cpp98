// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <Fallout/ProtoManager.hpp>

using namespace Fallout;

bool ProtoManager::Read32BE(const std::vector<unsigned char>& buf, size_t offset, unsigned int& outVal)
{
	if (offset + 4 > buf.size())
	{
		return false;
	}

	outVal = (static_cast<unsigned int>(buf[offset]) << 24) |
		(static_cast<unsigned int>(buf[offset + 1]) << 16) |
		(static_cast<unsigned int>(buf[offset + 2]) << 8) |
		static_cast<unsigned int>(buf[offset + 3]);
	return true;
}

ProtoManager::ProtoManager(const DatManager& datManager) :
	_datManager(datManager)
{
	for (int i = 0; i < 6; ++i)
	{
		_listsLoaded[i] = false;
	}
}

bool ProtoManager::Init()
{
	const char* paths[6] = {
		"proto/items/items.lst",
		"proto/critters/critters.lst",
		"proto/scenery/scenery.lst",
		"proto/walls/walls.lst",
		"proto/tiles/tiles.lst",
		"proto/misc/misc.lst"
	};

	for (int i = 0; i < 6; ++i)
	{
		std::vector<unsigned char> buf;
		if (_datManager.ReadFile(paths[i], buf))
		{
			_listsLoaded[i] = LstReader::ReadFromBuffer(buf, _lists[i], true);
		}
	}

	return _listsLoaded[0] && _listsLoaded[1] && _listsLoaded[2] && _listsLoaded[3];
}

const ProtoInfo* ProtoManager::GetProto(unsigned int pid) const
{
	ProtoCache::const_iterator it = _cache.find(pid);
	if (it != _cache.end())
	{
		return &it->second;
	}

	unsigned int objType = (pid >> 24) & 0xFF;
	unsigned int protoIndex = pid & 0xFFFFFF;

	if (objType >= 6 || protoIndex == 0 || !_listsLoaded[objType] || !_lists[objType].IsValidIndex(protoIndex - 1))
	{
		return NULL;
	}

	const char* folders[6] = { "items", "critters", "scenery", "walls", "tiles", "misc" };
	std::string proPath = std::string("proto/") + folders[objType] + "/" + _lists[objType].GetEntry(protoIndex - 1);

	std::vector<unsigned char> proBuf;
	if (!_datManager.ReadFile(proPath, proBuf) || proBuf.size() < 24)
	{
		return NULL;
	}

	ProtoInfo info;
	info.pid = pid;
	Read32BE(proBuf, 4, info.textId);
	Read32BE(proBuf, 8, info.frmId);
	Read32BE(proBuf, 20, info.flags);

	if (proBuf.size() >= 28)
	{
		Read32BE(proBuf, 24, info.flagsExt);
	}

	if ((objType == 0 || objType == 2) && proBuf.size() >= 36)
	{
		Read32BE(proBuf, 32, info.subType);
	}

	return &_cache.insert(std::make_pair(pid, info)).first->second;
}
