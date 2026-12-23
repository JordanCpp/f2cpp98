// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <Media/Texture.hpp>
#include <GUI/ComboBox.hpp>

using namespace Gui;

namespace
{
	const std::string EMPTY_ITEM;
}

ComboBox::ComboBox(Media::TextManager& textManager, int x, int y, int width, int height, int itemHeight) :
	Widget(x, y, width, height),
	_textManager(textManager),
	_selectedIndex(0),
	_scrollOffset(0),
	_maxVisibleItems(15),
	_isExpanded(false),
	_itemHeight(itemHeight),
	_fontPath("data/fonts/Fallout-Classic-Dialog-Regular.ttf"),
	_fontSize(14),
	_textColor(230, 230, 230, 255),
	_borderColor(120, 120, 120, 255),
	_selectedColor(70, 110, 170, 255),
	_onItemSelected(NULL),
	_userData(NULL)
{
	_backgroundColor = Media::Color(50, 50, 50, 255);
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
}

void ComboBox::ClearItems()
{
	_items.clear();
	_selectedIndex = 0;
	_scrollOffset = 0;
	_isExpanded = false;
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

void ComboBox::Render(Media::Render& render)
{
	if (!_visible)
	{
		return;
	}

	render.FillRect(_pos, _size, _backgroundColor);
	render.DrawRect(_pos, _size, _borderColor);

	const std::string& selectedText = GetSelectedItem();
	if (!selectedText.empty())
	{
		Media::Texture* tex = _textManager.GetText(_fontPath, _fontSize, _textColor, selectedText);
		if (tex)
		{
			Media::Vec2i textPos(_pos.x + 6, _pos.y + (_size.y - tex->Size().y) / 2);
			render.Draw(tex, textPos);
		}
	}

	if (!_isExpanded || _items.empty())
	{
		return;
	}

	int totalCount = static_cast<int>(_items.size());
	int visibleCount = (totalCount < _maxVisibleItems) ? totalCount : _maxVisibleItems;

	int listX = _pos.x;
	int listY = _pos.y + _size.y;
	int listW = _size.x;
	int listH = visibleCount * _itemHeight;

	render.FillRect(Media::Vec2i(listX, listY), Media::Vec2i(listW, listH), Media::Color(40, 40, 40, 255));
	render.DrawRect(Media::Vec2i(listX, listY), Media::Vec2i(listW, listH), _borderColor);

	for (int i = 0; i < visibleCount; ++i)
	{
		int itemIdx = _scrollOffset + i;
		if (itemIdx >= totalCount)
		{
			break;
		}

		int itemY = listY + i * _itemHeight;
		Media::Vec2i itemPos(listX, itemY);
		Media::Vec2i itemSize(listW, _itemHeight);

		if (itemIdx == _selectedIndex)
		{
			render.FillRect(itemPos, itemSize, _selectedColor);
		}
		render.DrawRect(itemPos, itemSize, Media::Color(70, 70, 70, 255));

		const std::string& text = _items[static_cast<size_t>(itemIdx)];
		if (!text.empty())
		{
			Media::Texture* tex = _textManager.GetText(_fontPath, _fontSize, _textColor, text);
			if (tex)
			{
				Media::Vec2i textPos(listX + 6, itemY + (_itemHeight - tex->Size().y) / 2);
				render.Draw(tex, textPos);
			}
		}
	}
}

bool ComboBox::HandleEvent(const Media::Event& event)
{
	if (!_visible)
	{
		return false;
	}

	if (event.Type == Media::IsEventMouseDown && event.Mouse.Button == Media::MouseButtonLeft)
	{
		int mx = event.Mouse.PosX;
		int my = event.Mouse.PosY;

		if (Contains(mx, my))
		{
			_isExpanded = !_isExpanded;
			return true;
		}

		if (_isExpanded && !_items.empty())
		{
			int totalCount = static_cast<int>(_items.size());
			int visibleCount = (totalCount < _maxVisibleItems) ? totalCount : _maxVisibleItems;
			int listX = _pos.x;
			int listY = _pos.y + _size.y;
			int listH = visibleCount * _itemHeight;

			if (mx >= listX && mx < listX + _size.x && my >= listY && my < listY + listH)
			{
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
