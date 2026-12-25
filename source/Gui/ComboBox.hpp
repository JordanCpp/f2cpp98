// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef GUI_COMBO_BOX_HPP
#define GUI_COMBO_BOX_HPP

#include <string>
#include <vector>
#include <GUI/Widget.hpp>
#include <Media/TextManager.hpp>

namespace Gui
{
	typedef void (*ComboBoxCallback)(int selectedIndex, void* userData);

	class ComboBox : public Widget
	{
	private:
		Media::TextManager& _textManager;
		std::vector<std::string> _items;
		int                      _selectedIndex;
		int                      _scrollOffset;
		int                      _maxVisibleItems;
		bool                     _isExpanded;
		int                      _itemHeight;

		bool                     _isDraggingScroll;
		int                      _dragStartY;
		int                      _dragStartOffset;

		std::string              _fontPath;
		int                      _fontSize;

		ComboBoxCallback         _onItemSelected;
		void* _userData;

		void GetThumbMetrics(int listY, int listH, int& thumbY, int& thumbH) const;

	public:
		ComboBox(Media::TextManager& textManager, int x, int y, int width, int height, int itemHeight);

		virtual void Render(Media::Render& render);
		virtual bool HandleEvent(const Media::Event& event);

		void AddItem(const std::string& item);
		void SetItems(const std::vector<std::string>& items);
		void ClearItems();
		void SetSelectedIndex(int index);
		void SetMaxVisibleItems(int count);
		void SetCallback(ComboBoxCallback callback, void* userData = NULL);
		void SetFont(const std::string& fontPath, int fontSize);

		int GetSelectedIndex() const;
		const std::string& GetSelectedItem() const;
		const std::vector<std::string>& GetItems() const { return _items; }
	};
}

#endif
