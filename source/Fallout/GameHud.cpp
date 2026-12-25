// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <vector>
#include <Fallout/Engine.hpp>
#include <Fallout/GameHud.hpp>

using namespace Fallout;

GameHud::GameHud(Engine& engine, Media::TextManager& textManager, Gui::Theme& theme, MapView& mapView) :
	_engine(engine),
	_mapView(mapView),
	_gui(),
	_roofBtn(textManager, 20, 20, 120, 32, "Roofs: ON"),
	_elev0Btn(textManager, 150, 20, 60, 32, "Lvl 0"),
	_elev1Btn(textManager, 220, 20, 60, 32, "Lvl 1"),
	_elev2Btn(textManager, 290, 20, 60, 32, "Lvl 2"),
	_mapCombo(textManager, 360, 20, 240, 32, 24)
{
	_gui.SetTheme(&theme);

	_roofBtn.SetCallback(&GameHud::OnToggleRoofs, this);
	_elev0Btn.SetCallback(&GameHud::OnSetElev0, this);
	_elev1Btn.SetCallback(&GameHud::OnSetElev1, this);
	_elev2Btn.SetCallback(&GameHud::OnSetElev2, this);

	_gui.AddWidget(&_roofBtn);
	_gui.AddWidget(&_elev0Btn);
	_gui.AddWidget(&_elev1Btn);
	_gui.AddWidget(&_elev2Btn);
	_gui.AddWidget(&_mapCombo);
}

GameHud::~GameHud()
{
}

void GameHud::Init(const DatManager& datManager)
{
	std::vector<std::string> maps;
	datManager.GetFilesByExtension(".map", maps);
	_mapCombo.SetItems(maps);
	_mapCombo.SetCallback(&GameHud::OnMapSelected, this);
}

void GameHud::SetActiveMap(const std::string& mapPath)
{
	const std::vector<std::string>& items = _mapCombo.GetItems();
	for (size_t i = 0; i < items.size(); ++i)
	{
		if (items[i] == mapPath)
		{
			_mapCombo.SetSelectedIndex(static_cast<int>(i));
			return;
		}
	}
	_mapCombo.SetSelectedIndex(0);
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

void GameHud::OnMapSelected(int selectedIndex, void* userData)
{
	(void)selectedIndex;
	GameHud* self = static_cast<GameHud*>(userData);
	self->_engine.LoadMap(self->_mapCombo.GetSelectedItem());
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
