// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef FALLOUT_PROTO_MANAGER_HPP
#define FALLOUT_PROTO_MANAGER_HPP

#include <map>
#include <Fallout/DatManager.hpp>
#include <Fallout/LstReader.hpp>

namespace Fallout
{
	struct ProtoInfo
	{
		unsigned int pid;
		unsigned int textId;
		unsigned int frmId;
		unsigned int flags;
		unsigned int flagsExt;
		unsigned int subType;

		ProtoInfo() : pid(0), textId(0), frmId(0), flags(0), flagsExt(0), subType(0) {}
	};

	class ProtoManager
	{
	private:
		const DatManager& _datManager;
		LstFile           _lists[6];
		bool              _listsLoaded[6];

		typedef std::map<unsigned int, ProtoInfo> ProtoCache;
		mutable ProtoCache _cache;

		static bool Read32BE(const std::vector<unsigned char>& buf, size_t offset, unsigned int& outVal);
	public:
		ProtoManager(const DatManager& datManager);
		bool Init();
		const ProtoInfo* GetProto(unsigned int pid) const;
	};
}

#endif
