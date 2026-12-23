// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef MEDIA_EVENT_HPP
#define MEDIA_EVENT_HPP

namespace Media
{
	enum
	{
		IsEventQuit = 1,
		IsEventMove
	};

	class EventQuit
	{
	public:
		int Type;
	};

	class EventMove
	{
	public:
		int Type;
		int PosX;
		int PosY;
	};

	class Event
	{
	public:
		int       Type;
		EventQuit Quit;
		EventMove Move;
	};
}

#endif
