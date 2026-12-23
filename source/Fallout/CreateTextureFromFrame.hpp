// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef FALLOUT_CREATE_TEXTURE_FROM_FRAME_HPP
#define FALLOUT_CREATE_TEXTURE_FROM_FRAME_HPP

#include <Media/Render.hpp>
#include <Fallout/FrmReader.hpp>
#include <Fallout/PalReader.hpp>

namespace Fallout
{
	Media::Texture* CreateTextureFromFrame(Media::Render& render, const Fallout::FrmFrame& frame, const Fallout::Palette& palette);
}

#endif
