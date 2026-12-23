// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef MEDIA_EVENT_MANAGER_HPP
#define MEDIA_EVENT_MANAGER_HPP

#include <Media/Event.hpp>

namespace Media
{
	class EventManager
	{
	private:
		bool _running;
	public:
		EventManager();
		bool GetEvent(Event& dstEvent);
		void StopEvent();
		bool IsRunning();
	};
}

#endif
