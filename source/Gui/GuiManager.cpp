// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <algorithm>
#include <GUI/GuiManager.hpp>

using namespace Gui;

GuiManager::GuiManager() :
	_activeTheme(&_defaultTheme)
{
}

GuiManager::~GuiManager()
{
	Clear();
}

void GuiManager::SetTheme(const Theme* theme)
{
	_activeTheme = (theme != NULL) ? theme : &_defaultTheme;

	for (size_t i = 0; i < _widgets.size(); ++i)
	{
		_widgets[i]->SetTheme(_activeTheme);
	}
}

const Theme* GuiManager::GetTheme() const
{
	return _activeTheme;
}

void GuiManager::Clear()
{
	_widgets.clear();
}

void GuiManager::AddWidget(Widget* widget)
{
	if (widget)
	{
		if (widget->GetTheme() == NULL)
		{
			widget->SetTheme(_activeTheme);
		}
		_widgets.push_back(widget);
	}
}

void GuiManager::RemoveWidget(Widget* widget)
{
	std::vector<Widget*>::iterator it = std::find(_widgets.begin(), _widgets.end(), widget);
	if (it != _widgets.end())
	{
		_widgets.erase(it);
	}
}

bool GuiManager::HandleEvent(const Media::Event& event)
{
	for (size_t i = _widgets.size(); i > 0; --i)
	{
		if (_widgets[i - 1]->HandleEvent(event))
		{
			return true;
		}
	}
	return false;
}

void GuiManager::Update(unsigned int dtMs)
{
	for (size_t i = 0; i < _widgets.size(); ++i)
	{
		_widgets[i]->Update(dtMs);
	}
}

void GuiManager::Render(Media::Render& render)
{
	for (size_t i = 0; i < _widgets.size(); ++i)
	{
		_widgets[i]->Render(render);
	}
}
