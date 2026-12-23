// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef GUI_MANAGER_HPP
#define GUI_MANAGER_HPP

#include <vector>
#include <GUI/Widget.hpp>

namespace Gui
{
	class GuiManager
	{
	private:
		std::vector<Widget*> _widgets;

		GuiManager(const GuiManager&);
		GuiManager& operator=(const GuiManager&);
	public:
		GuiManager();
		~GuiManager();

		void Clear();
		void AddWidget(Widget* widget);
		void RemoveWidget(Widget* widget);
		bool HandleEvent(const Media::Event& event);
		void Update(unsigned int dtMs);
		void Render(Media::Render& render);
	};
}

#endif
