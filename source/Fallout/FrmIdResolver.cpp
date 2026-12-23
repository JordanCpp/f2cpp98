// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <Fallout/FrmIdResolver.hpp>

using namespace Fallout;

FrmIdResolver::FrmIdResolver()
{
	for (int i = 0; i < 8; ++i)
	{
		_loaded[i] = false;
	}
}

bool FrmIdResolver::Init(const DatManager& datManager)
{
	const char* paths[8] = {
		"art/items/items.lst",
		"art/critters/critters.lst",
		"art/scenery/scenery.lst",
		"art/walls/walls.lst",
		"art/tiles/tiles.lst",
		"art/misc/misc.lst",
		"art/intrface/intrface.lst",
		"art/inven/inven.lst"
	};

	for (int i = 0; i < 8; ++i)
	{
		std::vector<unsigned char> buf;
		if (datManager.ReadFile(paths[i], buf))
		{
			_loaded[i] = LstReader::ReadFromBuffer(buf, _lists[i], true);
		}
	}

	return _loaded[0] && _loaded[1] && _loaded[2] && _loaded[3];
}

std::string FrmIdResolver::BuildCritterFrmName(const std::string& baseName, unsigned int fid)
{
	unsigned int animCode = (fid >> 16) & 0xFF;
	unsigned int weaponCode = (fid >> 12) & 0x0F;

	const char weaponChars[16] = {
		'a', 'd', 'e', 'f', 'g', 'h', 'i', 'j',
		'k', 'l', 'm', 'a', 'a', 'a', 'a', 'a'
	};

	char suffix[3];
	if (animCode == 0)
	{
		suffix[0] = weaponChars[weaponCode];
		suffix[1] = 'a';
	}
	else if (animCode == 1)
	{
		suffix[0] = weaponChars[weaponCode];
		suffix[1] = 'b';
	}
	else
	{
		suffix[0] = 'b';
		suffix[1] = static_cast<char>('a' + ((animCode - 20) & 0x0F));
	}

	suffix[2] = '\0';

	return baseName + suffix + ".frm";
}

std::string FrmIdResolver::ResolvePath(unsigned int fid) const
{
	unsigned int type = (fid >> 24) & 0x0F;
	unsigned int index = fid & 0x0FFF;

	if (type >= 8 || !_loaded[type] || !_lists[type].IsValidIndex(index))
	{
		return "";
	}

	const char* folders[8] = {
		"art/items/",
		"art/critters/",
		"art/scenery/",
		"art/walls/",
		"art/tiles/",
		"art/misc/",
		"art/intrface/",
		"art/inven/"
	};

	const std::string& entry = _lists[type].GetEntry(index);

	if (type == 1)
	{
		return std::string(folders[1]) + BuildCritterFrmName(entry, fid);
	}

	return std::string(folders[type]) + entry;
}
