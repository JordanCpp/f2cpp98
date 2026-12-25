// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <Media/Texture.hpp>
#include <GUI/ComboBox.hpp>

using namespace Gui;

const std::string EMPTY_ITEM;

ComboBox::ComboBox(Media::TextManager& textManager, int x, int y, int width, int height, int itemHeight) :
	Widget(x, y, width, height),
	_textManager(textManager),
	_selectedIndex(0),
	_scrollOffset(0),
	_maxVisibleItems(15),
	_isExpanded(false),
	_itemHeight(itemHeight),
	_isDraggingScroll(false),
	_dragStartY(0),
	_dragStartOffset(0),
	_fontPath(""),
	_fontSize(0),
	_onItemSelected(NULL),
	_userData(NULL)
{
}

void ComboBox::AddItem(const std::string& item)
{
	_items.push_back(item);
}

void ComboBox::SetItems(const std::vector<std::string>& items)
{
	_items = items;
	_selectedIndex = 0;
	_scrollOffset = 0;
	_isExpanded = false;
	_isDraggingScroll = false;
}

void ComboBox::ClearItems()
{
	_items.clear();
	_selectedIndex = 0;
	_scrollOffset = 0;
	_isExpanded = false;
	_isDraggingScroll = false;
}

void ComboBox::SetSelectedIndex(int index)
{
	if (index >= 0 && index < static_cast<int>(_items.size()))
	{
		_selectedIndex = index;
	}
}

void ComboBox::SetMaxVisibleItems(int count)
{
	if (count > 0)
	{
		_maxVisibleItems = count;
	}
}

void ComboBox::SetCallback(ComboBoxCallback callback, void* userData)
{
	_onItemSelected = callback;
	_userData = userData;
}

void ComboBox::SetFont(const std::string& fontPath, int fontSize)
{
	_fontPath = fontPath;
	_fontSize = fontSize;
}

int ComboBox::GetSelectedIndex() const
{
	return _selectedIndex;
}

const std::string& ComboBox::GetSelectedItem() const
{
	if (_selectedIndex >= 0 && _selectedIndex < static_cast<int>(_items.size()))
	{
		return _items[static_cast<size_t>(_selectedIndex)];
	}
	return EMPTY_ITEM;
}

void ComboBox::GetThumbMetrics(int listY, int listH, int& thumbY, int& thumbH) const
{
	int totalCount = static_cast<int>(_items.size());
	int maxOffset = totalCount - _maxVisibleItems;

	int trackY = listY + 2;
	int trackH = listH - 4;

	thumbH = (trackH * _maxVisibleItems) / totalCount;
	if (thumbH < 16)
	{
		thumbH = 16;
	}
	if (thumbH > trackH)
	{
		thumbH = trackH;
	}

	int movableTrackH = trackH - thumbH;
	thumbY = trackY;
	if (maxOffset > 0 && movableTrackH > 0)
	{
		thumbY = trackY + (_scrollOffset * movableTrackH) / maxOffset;
	}
}

void ComboBox::Render(Media::Render& render)
{
	if (!_visible || !_theme)
	{
		return;
	}

	const ComboBoxStyle& style = _theme->GetComboBoxStyle();
	const std::string& font = _fontPath.empty() ? style.fontPath : _fontPath;
	int fontSize = (_fontSize > 0) ? _fontSize : style.fontSize;

	DrawBevelBox(render, _pos, _size, style.bgColor, style.borderColor,
		style.lightBevel, style.darkBevel, style.useBevel, true);

	const std::string& selectedText = GetSelectedItem();
	if (!selectedText.empty())
	{
		Media::Texture* tex = _textManager.GetText(font, fontSize, style.textColor, selectedText);
		if (tex)
		{
			Media::Vec2i textPos(_pos.x + style.paddingX, _pos.y + (_size.y - tex->Size().y) / 2);
			render.Draw(tex, textPos);
		}
	}

	if (!_isExpanded || _items.empty())
	{
		return;
	}

	int totalCount = static_cast<int>(_items.size());
	bool hasScrollbar = (totalCount > _maxVisibleItems);
	int visibleCount = hasScrollbar ? _maxVisibleItems : totalCount;

	int listX = _pos.x;
	int listY = _pos.y + _size.y;
	int listW = _size.x;
	int listH = visibleCount * _itemHeight;
	int sbWidth = hasScrollbar ? style.scrollbarWidth : 0;
	int contentW = listW - sbWidth;

	DrawBevelBox(render, Media::Vec2i(listX, listY), Media::Vec2i(listW, listH),
		style.listBgColor, style.borderColor, style.lightBevel, style.darkBevel, style.useBevel, false);

	for (int i = 0; i < visibleCount; ++i)
	{
		int itemIdx = _scrollOffset + i;
		if (itemIdx >= totalCount)
		{
			break;
		}

		int itemY = listY + i * _itemHeight;
		bool isSelected = (itemIdx == _selectedIndex);

		if (isSelected)
		{
			render.FillRect(
				Media::Vec2i(listX + 2, itemY + 1),
				Media::Vec2i(contentW - 4, _itemHeight - 2),
				style.selectedBgColor
			);
		}

		const std::string& text = _items[static_cast<size_t>(itemIdx)];
		if (!text.empty())
		{
			const Media::Color& rowColor = isSelected ? style.selectedTextColor : style.textColor;
			Media::Texture* tex = _textManager.GetText(font, fontSize, rowColor, text);
			if (tex)
			{
				Media::Vec2i textPos(listX + style.paddingX, itemY + (_itemHeight - tex->Size().y) / 2);
				render.Draw(tex, textPos);
			}
		}
	}

	if (hasScrollbar)
	{
		int sbX = listX + contentW;
		render.FillRect(
			Media::Vec2i(sbX, listY + 1),
			Media::Vec2i(sbWidth - 1, listH - 2),
			style.scrollbarBgColor
		);

		int thumbY = 0;
		int thumbH = 0;
		GetThumbMetrics(listY, listH, thumbY, thumbH);

		DrawBevelBox(render, Media::Vec2i(sbX + 1, thumbY), Media::Vec2i(sbWidth - 3, thumbH),
			style.scrollbarThumbColor, style.borderColor, style.lightBevel, style.darkBevel, style.useBevel, false);
	}
}

bool ComboBox::HandleEvent(const Media::Event& event)
{
	if (!_visible)
	{
		return false;
	}

	int sbWidth = (_theme != NULL) ? _theme->GetComboBoxStyle().scrollbarWidth : 14;

	if (event.Type == Media::IsEventMove && _isDraggingScroll && _isExpanded)
	{
		int totalCount = static_cast<int>(_items.size());
		int maxOffset = totalCount - _maxVisibleItems;
		if (maxOffset > 0)
		{
			int listY = _pos.y + _size.y;
			int listH = _maxVisibleItems * _itemHeight;
			int thumbY = 0;
			int thumbH = 0;
			GetThumbMetrics(listY, listH, thumbY, thumbH);

			int movableTrackH = (listH - 4) - thumbH;
			if (movableTrackH > 0)
			{
				int deltaY = event.Move.PosY - _dragStartY;
				int newOffset = _dragStartOffset + (deltaY * maxOffset) / movableTrackH;
				if (newOffset < 0) newOffset = 0;
				if (newOffset > maxOffset) newOffset = maxOffset;
				_scrollOffset = newOffset;
			}
		}
		return true;
	}
	else if (event.Type == Media::IsEventMouseUp && event.Mouse.Button == Media::MouseButtonLeft)
	{
		if (_isDraggingScroll)
		{
			_isDraggingScroll = false;
			return true;
		}
	}
	else if (event.Type == Media::IsEventMouseDown && event.Mouse.Button == Media::MouseButtonLeft)
	{
		int mx = event.Mouse.PosX;
		int my = event.Mouse.PosY;

		if (Contains(mx, my))
		{
			_isExpanded = !_isExpanded;
			_isDraggingScroll = false;
			return true;
		}

		if (_isExpanded && !_items.empty())
		{
			int totalCount = static_cast<int>(_items.size());
			bool hasScrollbar = (totalCount > _maxVisibleItems);
			int visibleCount = hasScrollbar ? _maxVisibleItems : totalCount;

			int listX = _pos.x;
			int listY = _pos.y + _size.y;
			int listW = _size.x;
			int listH = visibleCount * _itemHeight;

			if (mx >= listX && mx < listX + listW && my >= listY && my < listY + listH)
			{
				int contentW = hasScrollbar ? (listW - sbWidth) : listW;

				if (hasScrollbar && mx >= listX + contentW)
				{
					int thumbY = 0;
					int thumbH = 0;
					GetThumbMetrics(listY, listH, thumbY, thumbH);

					if (my >= thumbY && my < thumbY + thumbH)
					{
						_isDraggingScroll = true;
						_dragStartY = my;
						_dragStartOffset = _scrollOffset;
					}
					else if (my < thumbY)
					{
						_scrollOffset -= _maxVisibleItems;
						if (_scrollOffset < 0) _scrollOffset = 0;
					}
					else
					{
						int maxOffset = totalCount - _maxVisibleItems;
						_scrollOffset += _maxVisibleItems;
						if (_scrollOffset > maxOffset) _scrollOffset = maxOffset;
					}
					return true;
				}

				int clickedRow = (my - listY) / _itemHeight;
				int newIndex = _scrollOffset + clickedRow;

				if (newIndex >= 0 && newIndex < totalCount)
				{
					_selectedIndex = newIndex;
					_isExpanded = false;

					if (_onItemSelected)
					{
						_onItemSelected(_selectedIndex, _userData);
					}
				}
				return true;
			}
			else
			{
				_isExpanded = false;
				_isDraggingScroll = false;
			}
		}
	}
	else if (event.Type == Media::IsEventMouseWheel && _isExpanded && !_items.empty())
	{
		int totalCount = static_cast<int>(_items.size());
		int maxOffset = totalCount - _maxVisibleItems;
		if (maxOffset > 0)
		{
			_scrollOffset -= event.Wheel.DeltaY;
			if (_scrollOffset < 0) _scrollOffset = 0;
			if (_scrollOffset > maxOffset) _scrollOffset = maxOffset;
		}
		return true;
	}

	return false;
}
