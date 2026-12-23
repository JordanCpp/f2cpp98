// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef FALLOUT_MAP_READER_HPP
#define FALLOUT_MAP_READER_HPP

#include <string>
#include <vector>
#include <Fallout/DatManager.hpp>
#include <Fallout/ProtoManager.hpp>

namespace Fallout
{
	enum ObjectType
	{
		ObjTypeItem = 0,
		ObjTypeCritter = 1,
		ObjTypeScenery = 2,
		ObjTypeWall = 3,
		ObjTypeTile = 4,
		ObjTypeMisc = 5
	};

	struct MapObject
	{
		int          hexPosition;
		int          offsetX;
		int          offsetY;
		int          frameIndex;
		int          direction;
		unsigned int fid;
		unsigned int flags;
		int          elevation;
		unsigned int pid;
		int          scriptId;
		int          inventoryCount;
		std::vector<MapObject> inventory;

		MapObject() :
			hexPosition(-1), offsetX(0), offsetY(0), frameIndex(0),
			direction(0), fid(0), flags(0), elevation(0),
			pid(0), scriptId(-1), inventoryCount(0)
		{
		}

		unsigned int GetType() const { return (pid >> 24) & 0xFF; }
		unsigned int GetProtoIndex() const { return pid & 0xFFFFFF; }
	};

	struct MapTile
	{
		unsigned short roofId;
		unsigned short floorId;

		MapTile() : roofId(0), floorId(0) {}
	};

	struct MapLevel
	{
		bool                   exists;
		std::vector<MapTile>   tiles;
		std::vector<MapObject> objects;

		MapLevel() : exists(false) {}
	};

	struct MapData
	{
		unsigned int version;
		std::string  name;
		int          defaultHex;
		int          defaultElevation;
		int          defaultDirection;
		int          numLocalVars;
		int          scriptId;
		unsigned int flags;
		int          darkness;
		int          numGlobalVars;
		int          mapId;
		unsigned int time;
		MapLevel     levels[3];
	};

	class MapReader
	{
	private:
		ProtoManager& _protoManager;
		 bool Read16BE(const std::vector<unsigned char>& buf, size_t& offset, unsigned short& outVal);
		 bool Read32BE(const std::vector<unsigned char>& buf, size_t& offset, unsigned int& outVal);
		 bool Read32SignedBE(const std::vector<unsigned char>& buf, size_t& offset, int& outVal);

		 bool SkipMapScripts(const std::vector<unsigned char>& buf, size_t& offset);
		 bool GetProtoSubType(const DatManager& datManager, unsigned int pid, unsigned int& outSubType);
		 bool ReadObject(const std::vector<unsigned char>& buf, size_t& offset, const DatManager& datManager, MapObject& outObj);
	public:
		MapReader(ProtoManager& protoManager);
		 bool ReadFromBuffer(const std::vector<unsigned char>& buffer, const DatManager& datManager, MapData& outMap);
	};
}

#endif
