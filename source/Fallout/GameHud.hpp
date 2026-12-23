// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef FALLOUT_GAME_HUD_HPP
#define FALLOUT_GAME_HUD_HPP

#include <Media/Event.hpp>
#include <Media/Render.hpp>
#include <Media/TextManager.hpp>
#include <GUI/GuiManager.hpp>
#include <GUI/Button.hpp>
#include <Fallout/MapView.hpp>

namespace Fallout
{
	class GameHud
	{
	private:
		MapView& _mapView;
		Gui::GuiManager _gui;

		Gui::Button     _roofBtn;
		Gui::Button     _elev0Btn;
		Gui::Button     _elev1Btn;
		Gui::Button     _elev2Btn;

		GameHud(const GameHud&);
		GameHud& operator=(const GameHud&);

		static void OnToggleRoofs(void* userData);
		static void OnSetElev0(void* userData);
		static void OnSetElev1(void* userData);
		static void OnSetElev2(void* userData);
	public:
		GameHud(Media::TextManager& textManager, MapView& mapView);
		~GameHud();

		bool HandleEvent(const Media::Event& event);
		void Update(unsigned int dtMs);
		void Render(Media::Render& render);
	};
}

#endif
