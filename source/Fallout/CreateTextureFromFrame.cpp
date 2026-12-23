// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <Media/Texture.hpp>
#include <Fallout/CreateTextureFromFrame.hpp>

namespace Fallout
{
	Media::Texture* CreateTextureFromFrame(Media::Render& render, const Fallout::FrmFrame& frame, const Fallout::Palette& palette)
	{
		size_t pixelCount = static_cast<size_t>(frame.width) * static_cast<size_t>(frame.height);
		if (pixelCount == 0 || frame.indices.size() < pixelCount)
		{
			return NULL;
		}

		std::vector<unsigned char> rgba(pixelCount * 4);

		for (size_t i = 0; i < pixelCount; ++i)
		{
			const Media::Color& col = palette.GetColor(frame.indices[i]);
			size_t dst = i * 4;
			rgba[dst] = col.r;
			rgba[dst + 1] = col.g;
			rgba[dst + 2] = col.b;
			rgba[dst + 3] = col.a;
		}

		return new Media::Texture(render, Media::Vec2i(frame.width, frame.height), 4, &rgba[0]);
	}
}
