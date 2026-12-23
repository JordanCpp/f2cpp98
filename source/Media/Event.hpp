// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef MEDIA_EVENT_HPP
#define MEDIA_EVENT_HPP

namespace Media
{
	enum EventType
	{
		IsEventNone = 0,
		IsEventQuit,
		IsEventMove,
		IsEventMouseDown,
		IsEventMouseUp,
		IsEventMouseWheel
	};

	enum MouseButton
	{
		MouseButtonLeft = 1,
		MouseButtonMiddle,
		MouseButtonRight
	};

	enum Key
	{
		KeyLeft = 0,
		KeyRight,
		KeyUp,
		KeyDown,
		KeyR,
		Key1,
		Key2,
		Key3,
		KeyCount
	};

	struct EventMove
	{
		int PosX;
		int PosY;
	};

	struct EventMouseButton
	{
		int Button;
		int PosX;
		int PosY;
	};

	struct EventMouseWheel
	{
		int DeltaY;
	};

	struct Event
	{
		int              Type;
		EventMove        Move;
		EventMouseButton Mouse;
		EventMouseWheel  Wheel;
	};
}

#endif
