// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <SDL.h>
#include <Media/EventManager.hpp>

namespace Media
{
	EventManager::EventManager() :
		_running(true)
	{
	}

	bool EventManager::GetEvent(Event& dstEvent)
	{
		SDL_Event event;

		if (SDL_PollEvent(&event))
		{
			if (event.type == SDL_QUIT)
			{
				dstEvent.Type = IsEventQuit;
			}
			else if (event.type == SDL_MOUSEMOTION)
			{
				dstEvent.Type = IsEventMove;
				dstEvent.Move.PosX = event.motion.x;
				dstEvent.Move.PosY = event.motion.y;
			}
			else
			{
				return false;
			}

			return true;
		}

		return false;
	}

	void EventManager::StopEvent()
	{
		_running = false;
	}

	bool EventManager::IsRunning()
	{
		return _running;
	}
}
