// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <Fallout/GameHud.hpp>

using namespace Fallout;

GameHud::GameHud(Media::TextManager& textManager, MapView& mapView) :
	_mapView(mapView),
	_roofBtn(textManager, 20, 20, 120, 32, "Roofs: ON"),
	_elev0Btn(textManager, 150, 20, 60, 32, "Lvl 0"),
	_elev1Btn(textManager, 220, 20, 60, 32, "Lvl 1"),
	_elev2Btn(textManager, 290, 20, 60, 32, "Lvl 2")
{
	_roofBtn.SetCallback(&GameHud::OnToggleRoofs, this);
	_elev0Btn.SetCallback(&GameHud::OnSetElev0, this);
	_elev1Btn.SetCallback(&GameHud::OnSetElev1, this);
	_elev2Btn.SetCallback(&GameHud::OnSetElev2, this);

	_gui.AddWidget(&_roofBtn);
	_gui.AddWidget(&_elev0Btn);
	_gui.AddWidget(&_elev1Btn);
	_gui.AddWidget(&_elev2Btn);
}

GameHud::~GameHud()
{
}

void GameHud::OnToggleRoofs(void* userData)
{
	GameHud* self = static_cast<GameHud*>(userData);
	bool nextState = !self->_mapView.GetShowRoofs();
	self->_mapView.SetShowRoofs(nextState);
	self->_roofBtn.SetText(nextState ? "Roofs: ON" : "Roofs: OFF");
}

void GameHud::OnSetElev0(void* userData)
{
	static_cast<GameHud*>(userData)->_mapView.SetElevation(0);
}

void GameHud::OnSetElev1(void* userData)
{
	static_cast<GameHud*>(userData)->_mapView.SetElevation(1);
}

void GameHud::OnSetElev2(void* userData)
{
	static_cast<GameHud*>(userData)->_mapView.SetElevation(2);
}

bool GameHud::HandleEvent(const Media::Event& event)
{
	return _gui.HandleEvent(event);
}

void GameHud::Update(unsigned int dtMs)
{
	_gui.Update(dtMs);
}

void GameHud::Render(Media::Render& render)
{
	_gui.Render(render);
}
