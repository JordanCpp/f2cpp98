// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <string.h>
#include <stdexcept>
#include <algorithm>
#include <Media/Utils.hpp>
#include <Fallout/MapReader.hpp>
#include <Fallout/LstReader.hpp>

using namespace Fallout;

const size_t MAP_HEADER_SIZE = 236;
const size_t MAP_TILES_WIDTH = 100;
const size_t MAP_TILES_HEIGHT = 100;
const size_t MAP_TILES_COUNT = MAP_TILES_WIDTH * MAP_TILES_HEIGHT;

struct MapObjectDepthCompare
{
	bool operator()(const Fallout::MapObject& a, const Fallout::MapObject& b) const
	{
		if (a.hexPosition != b.hexPosition)
		{
			return a.hexPosition < b.hexPosition;
		}

		bool aFlat = (a.flags & 0x00000010) != 0;
		bool bFlat = (b.flags & 0x00000010) != 0;

		if (aFlat != bFlat)
		{
			return aFlat;
		}

		return a.offsetY < b.offsetY;
	}
};

MapReader::MapReader(ProtoManager& protoManager) :
	_protoManager(protoManager)
{
}

bool MapReader::Read16BE(const std::vector<unsigned char>& buf, size_t& offset, unsigned short& outVal)
{
	if (offset + 2 > buf.size())
	{
		return false;
	}

	outVal = static_cast<unsigned short>(
		(static_cast<unsigned int>(buf[offset]) << 8) |
		static_cast<unsigned int>(buf[offset + 1]));
	offset += 2;
	return true;
}

bool MapReader::Read32BE(const std::vector<unsigned char>& buf, size_t& offset, unsigned int& outVal)
{
	if (offset + 4 > buf.size())
	{
		return false;
	}

	outVal = (static_cast<unsigned int>(buf[offset]) << 24) |
		(static_cast<unsigned int>(buf[offset + 1]) << 16) |
		(static_cast<unsigned int>(buf[offset + 2]) << 8) |
		static_cast<unsigned int>(buf[offset + 3]);
	offset += 4;
	return true;
}

bool MapReader::Read32SignedBE(const std::vector<unsigned char>& buf, size_t& offset, int& outVal)
{
	unsigned int raw = 0;
	if (!Read32BE(buf, offset, raw))
	{
		return false;
	}
	outVal = static_cast<int>(raw);
	return true;
}

bool MapReader::SkipMapScripts(const std::vector<unsigned char>& buf, size_t& offset)
{
	for (int seq = 0; seq < 5; ++seq)
	{
		int count = 0;
		if (!Read32SignedBE(buf, offset, count) || count < 0 || count > 100000)
		{
			return false;
		}

		if (count > 0)
		{
			int loop = ((count + 15) / 16) * 16;
			int check = 0;

			for (int j = 0; j < loop; ++j)
			{
				unsigned int scriptPid = 0;
				int nextScript = 0;
				if (!Read32BE(buf, offset, scriptPid) || !Read32SignedBE(buf, offset, nextScript))
				{
					return false;
				}

				unsigned int scriptType = (scriptPid >> 24) & 0xFF;
				if (scriptType == 1)
				{
					if (offset + 8 > buf.size()) return false;
					offset += 8;
				}
				else if (scriptType == 2)
				{
					if (offset + 4 > buf.size()) return false;
					offset += 4;
				}

				if (offset + 56 > buf.size())
				{
					return false;
				}
				offset += 56;

				if ((j % 16) == 15)
				{
					int v = 0;
					int dummy = 0;
					if (!Read32SignedBE(buf, offset, v) || !Read32SignedBE(buf, offset, dummy))
					{
						return false;
					}
					check += v;
				}
			}

			if (check != count)
			{
				return false;
			}
		}
	}

	return true;
}

bool MapReader::GetProtoSubType(unsigned int pid, unsigned int& outSubType)
{
	const ProtoInfo* proto = _protoManager.GetProto(pid);
	if (!proto)
	{
		return false;
	}

	outSubType = proto->subType;
	return true;
}

bool MapReader::ReadObject(const std::vector<unsigned char>& buf, size_t& offset, unsigned int mapVersion, MapObject& outObj)
{
	if (offset + 88 > buf.size())
	{
		return false;
	}

	int dummy = 0;
	unsigned int udummy = 0;

	Read32SignedBE(buf, offset, dummy);                  // 0x00: unknown 0
	Read32SignedBE(buf, offset, outObj.hexPosition);     // 0x04: hex grid position [-1..39999]
	Read32SignedBE(buf, offset, outObj.offsetX);         // 0x08: X
	Read32SignedBE(buf, offset, outObj.offsetY);         // 0x0C: Y
	Read32SignedBE(buf, offset, dummy);                  // 0x10: PU
	Read32SignedBE(buf, offset, dummy);                  // 0x14: SY
	Read32SignedBE(buf, offset, outObj.frameIndex);      // 0x18: frame number
	Read32SignedBE(buf, offset, outObj.direction);       // 0x1C: orientation [0..5]
	Read32BE(buf, offset, outObj.fid);                   // 0x20: FRM PID
	Read32BE(buf, offset, outObj.flags);                 // 0x24: flags
	Read32SignedBE(buf, offset, outObj.elevation);       // 0x28: elevation [0..2]
	Read32BE(buf, offset, outObj.pid);                   // 0x2C: PROTO PID
	Read32SignedBE(buf, offset, dummy);                  // 0x30: critter index
	Read32SignedBE(buf, offset, dummy);                  // 0x34: light radius
	Read32SignedBE(buf, offset, dummy);                  // 0x38: light intensity
	Read32SignedBE(buf, offset, dummy);                  // 0x3C: outline color
	Read32BE(buf, offset, udummy);                       // 0x40: map script PID
	Read32SignedBE(buf, offset, outObj.scriptId);        // 0x44: script ID
	Read32SignedBE(buf, offset, outObj.inventoryCount);  // 0x48: inventory count
	Read32SignedBE(buf, offset, dummy);                  // 0x4C: max inventory slots
	Read32SignedBE(buf, offset, dummy);                  // 0x50: unknown 10
	Read32SignedBE(buf, offset, dummy);                  // 0x54: unknown 11

	unsigned int objType = outObj.GetType();
	size_t extraBytes = 0;

	if (objType == ObjTypeCritter)
	{
		extraBytes = 40;
	}
	else if (objType == ObjTypeItem)
	{
		const ProtoInfo* proto = _protoManager.GetProto(outObj.pid);
		if (!proto)
		{
			return false;
		}

		if (proto->subType == 3)
		{
			extraBytes = 8;
		}
		else if (proto->subType == 4 || proto->subType == 5 || proto->subType == 6)
		{
			extraBytes = 4;
		}
	}
	else if (objType == ObjTypeScenery)
	{
		const ProtoInfo* proto = _protoManager.GetProto(outObj.pid);
		if (!proto)
		{
			return false;
		}

		if (proto->subType == 0)
		{
			extraBytes = 4;
		}
		else if (proto->subType == 3 || proto->subType == 4)
		{
			extraBytes = (mapVersion == 20) ? 8 : 4;
		}
		else if (proto->subType == 1 || proto->subType == 2)
		{
			extraBytes = 8;
		}
	}
	else if (objType == ObjTypeMisc)
	{
		unsigned int pIdx = outObj.GetProtoIndex();
		if (pIdx >= 16 && pIdx <= 23)
		{
			extraBytes = 16; // Exit Grid
		}
	}

	if (offset + extraBytes > buf.size())
	{
		return false;
	}
	offset += extraBytes;

	if (outObj.inventoryCount < 0 || outObj.inventoryCount > 10000)
	{
		return false;
	}

	if (outObj.inventoryCount > 0)
	{
		const size_t invCount = static_cast<size_t>(outObj.inventoryCount);
		outObj.inventory.resize(invCount);
		for (size_t i = 0; i < invCount; ++i)
		{
			int itemQuantity = 0;
			if (!Read32SignedBE(buf, offset, itemQuantity))
			{
				return false;
			}
			if (!ReadObject(buf, offset, mapVersion, outObj.inventory[i]))
			{
				return false;
			}
		}
	}

	return true;
}

bool MapReader::ReadFromBuffer(const std::vector<unsigned char>& buffer, MapData& outMap)
{
	if (buffer.size() < MAP_HEADER_SIZE)
	{
		return false;
	}

	size_t offset = 0;

	if (!Read32BE(buffer, offset, outMap.version))
	{
		return false;
	}

	if (outMap.version != 19 && outMap.version != 20)
	{
		return false;
	}

	char nameBuf[17];
	memcpy(nameBuf, &buffer[offset], 16);
	nameBuf[16] = '\0';
	outMap.name = nameBuf;
	offset += 16;

	if (!Read32SignedBE(buffer, offset, outMap.defaultHex) ||
		!Read32SignedBE(buffer, offset, outMap.defaultElevation) ||
		!Read32SignedBE(buffer, offset, outMap.defaultDirection) ||
		!Read32SignedBE(buffer, offset, outMap.numLocalVars) ||
		!Read32SignedBE(buffer, offset, outMap.scriptId) ||
		!Read32BE(buffer, offset, outMap.flags) ||
		!Read32SignedBE(buffer, offset, outMap.darkness) ||
		!Read32SignedBE(buffer, offset, outMap.numGlobalVars) ||
		!Read32SignedBE(buffer, offset, outMap.mapId) ||
		!Read32BE(buffer, offset, outMap.time))
	{
		return false;
	}

	if (outMap.numGlobalVars < 0 || outMap.numLocalVars < 0)
	{
		return false;
	}

	offset = MAP_HEADER_SIZE;

	const size_t totalVars = static_cast<size_t>(outMap.numGlobalVars) + static_cast<size_t>(outMap.numLocalVars);
	if (totalVars > (buffer.size() - offset) / 4)
	{
		return false;
	}
	offset += totalVars * 4;

	outMap.levels[0].exists = ((outMap.flags & 0x2) == 0);
	outMap.levels[1].exists = ((outMap.flags & 0x4) == 0);
	outMap.levels[2].exists = ((outMap.flags & 0x8) == 0);

	for (int lvl = 0; lvl < 3; ++lvl)
	{
		outMap.levels[lvl].tiles.clear();

		if (!outMap.levels[lvl].exists)
		{
			continue;
		}

		outMap.levels[lvl].tiles.resize(MAP_TILES_COUNT);

		for (size_t i = 0; i < MAP_TILES_COUNT; ++i)
		{
			if (!Read16BE(buffer, offset, outMap.levels[lvl].tiles[i].roofId) ||
				!Read16BE(buffer, offset, outMap.levels[lvl].tiles[i].floorId))
			{
				return false;
			}
		}
	}

	if (!SkipMapScripts(buffer, offset))
	{
		return false;
	}

	int totalObjects = 0;
	if (!Read32SignedBE(buffer, offset, totalObjects) || totalObjects < 0 || totalObjects > 200000)
	{
		return false;
	}

	for (int lvl = 0; lvl < 3; ++lvl)
	{
		outMap.levels[lvl].objects.clear();

		int levelObjCount = 0;
		if (!Read32SignedBE(buffer, offset, levelObjCount) || levelObjCount < 0 || levelObjCount > 200000)
		{
			return false;
		}

		const size_t objCount = static_cast<size_t>(levelObjCount);
		outMap.levels[lvl].objects.resize(objCount);
		for (size_t i = 0; i < objCount; ++i)
		{
			if (!ReadObject(buffer, offset, outMap.version, outMap.levels[lvl].objects[i]) ||
				outMap.levels[lvl].objects[i].pid == 0)
			{
				return false;
			}
		}

		std::sort(outMap.levels[lvl].objects.begin(), outMap.levels[lvl].objects.end(), MapObjectDepthCompare());
	}

	return true;
}
