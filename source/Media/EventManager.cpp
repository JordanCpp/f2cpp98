// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <SDL.h>
#include <Media/EventManager.hpp>

namespace Media
{
	namespace
	{
		SDL_Scancode MapKeyToScancode(Key key)
		{
			switch (key)
			{
			case KeyLeft:  return SDL_SCANCODE_LEFT;
			case KeyRight: return SDL_SCANCODE_RIGHT;
			case KeyUp:    return SDL_SCANCODE_UP;
			case KeyDown:  return SDL_SCANCODE_DOWN;
			case KeyR:     return SDL_SCANCODE_R;
			case Key1:     return SDL_SCANCODE_1;
			case Key2:     return SDL_SCANCODE_2;
			case Key3:     return SDL_SCANCODE_3;
			default:       return SDL_SCANCODE_UNKNOWN;
			}
		}

		int MapMouseButton(Uint8 button)
		{
			if (button == SDL_BUTTON_LEFT)   return MouseButtonLeft;
			if (button == SDL_BUTTON_MIDDLE) return MouseButtonMiddle;
			if (button == SDL_BUTTON_RIGHT)  return MouseButtonRight;
			return 0;
		}
	}

	EventManager::EventManager() :
		_running(true)
	{
	}

	bool EventManager::GetEvent(Event& dstEvent)
	{
		SDL_Event event;

		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_QUIT)
			{
				dstEvent.Type = IsEventQuit;
				return true;
			}
			else if (event.type == SDL_MOUSEMOTION)
			{
				dstEvent.Type = IsEventMove;
				dstEvent.Move.PosX = event.motion.x;
				dstEvent.Move.PosY = event.motion.y;
				return true;
			}
			else if (event.type == SDL_MOUSEBUTTONDOWN)
			{
				dstEvent.Type = IsEventMouseDown;
				dstEvent.Mouse.Button = MapMouseButton(event.button.button);
				dstEvent.Mouse.PosX = event.button.x;
				dstEvent.Mouse.PosY = event.button.y;
				return true;
			}
			else if (event.type == SDL_MOUSEBUTTONUP)
			{
				dstEvent.Type = IsEventMouseUp;
				dstEvent.Mouse.Button = MapMouseButton(event.button.button);
				dstEvent.Mouse.PosX = event.button.x;
				dstEvent.Mouse.PosY = event.button.y;
				return true;
			}
			else if (event.type == SDL_MOUSEWHEEL)
			{
				dstEvent.Type = IsEventMouseWheel;
				int delta = event.wheel.y;
				if (event.wheel.direction == SDL_MOUSEWHEEL_FLIPPED)
				{
					delta = -delta;
				}
				dstEvent.Wheel.DeltaY = delta;
				return true;
			}
		}

		return false;
	}

	void EventManager::StopEvent()
	{
		_running = false;
	}

	bool EventManager::IsRunning() const
	{
		return _running;
	}

	bool EventManager::IsKeyDown(Key key) const
	{
		SDL_Scancode scancode = MapKeyToScancode(key);
		if (scancode == SDL_SCANCODE_UNKNOWN)
		{
			return false;
		}

		int numKeys = 0;
		const Uint8* state = SDL_GetKeyboardState(&numKeys);
		if (!state || scancode >= numKeys)
		{
			return false;
		}

		return state[scancode] != 0;
	}

	Vec2i EventManager::GetMousePos() const
	{
		int x = 0;
		int y = 0;
		SDL_GetMouseState(&x, &y);
		return Vec2i(x, y);
	}
}
