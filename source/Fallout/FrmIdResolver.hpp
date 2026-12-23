// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef FALLOUT_FRM_ID_RESOLVER_HPP
#define FALLOUT_FRM_ID_RESOLVER_HPP

#include <string>
#include <Fallout/DatManager.hpp>
#include <Fallout/LstReader.hpp>

namespace Fallout
{
	class FrmIdResolver
	{
	private:
		LstFile _lists[8];
		bool    _loaded[8];

		static std::string BuildCritterFrmName(const std::string& baseName, unsigned int fid);
	public:
		FrmIdResolver();
		bool Init(const DatManager& datManager);
		std::string ResolvePath(unsigned int fid) const;
	};
}

#endif
