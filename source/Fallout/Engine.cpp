// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <stdexcept>
#include <vector>
#include <Fallout/Engine.hpp>

namespace Fallout
{
	Engine::Engine() :
		_window(Media::Vec2i(1024, 768), "Fallout 2 Engine"),
		_render(_window),
		_spriteManager(_render, _datManager, _palette, _frmReader),
		_mapView(Media::Vec2i(1024, 768), _frmResolver),
		_protoManager(_datManager),
		_mapReader(_protoManager)
	{
		if (!_datManager.AddArchive("master.dat"))
		{
			throw std::runtime_error("Failed to load master.dat");
		}

		_datManager.AddArchive("critter.dat");

		std::vector<unsigned char> palBuf;
		if (!_datManager.ReadFile("color.pal", palBuf) || !PalReader::ReadFromBuffer(palBuf, _palette))
		{
			throw std::runtime_error("Failed to load color.pal");
		}

		std::vector<unsigned char> lstBuf;
		if (!_datManager.ReadFile("art/tiles/tiles.lst", lstBuf) || !LstReader::ReadFromBuffer(lstBuf, _tilesLst))
		{
			throw std::runtime_error("Failed to load art/tiles/tiles.lst");
		}

		_protoManager.Init();

		std::vector<unsigned char> mapBuf;
		if (!_datManager.ReadFile("maps/kladwtwn.map", mapBuf) || !_mapReader.ReadFromBuffer(mapBuf, _mapData))
		{
			throw std::runtime_error("Failed to load maps/kladwtwn.map");
		}

		_frmResolver.Init(_datManager);

		_mapView.SetElevation(_mapData.defaultElevation);
		_mapView.CenterOnHex(_mapData.defaultHex);
	}

	Engine::~Engine()
	{
	}

	void Engine::ProcessEvents()
	{
		Media::Event event;
		while (_eventManager.GetEvent(event))
		{
			if (event.Type == Media::IsEventQuit)
			{
				_eventManager.StopEvent();
			}
		}
	}

	void Engine::Update(unsigned int dtMs)
	{
		const Uint8* keys = SDL_GetKeyboardState(NULL);

		static bool rWasDown = false;
		bool rDown = (keys[SDL_SCANCODE_R] != 0);
		if (rDown && !rWasDown)
		{
			_mapView.SetShowRoofs(!_mapView.GetShowRoofs());
		}
		rWasDown = rDown;

		if (keys[SDL_SCANCODE_1]) _mapView.SetElevation(0);
		if (keys[SDL_SCANCODE_2]) _mapView.SetElevation(1);
		if (keys[SDL_SCANCODE_3]) _mapView.SetElevation(2);

		static unsigned int scrollAccum = 0;
		const unsigned int scrollSpeed = 600;
		scrollAccum += scrollSpeed * dtMs;
		int moveStep = static_cast<int>(scrollAccum / 1000);
		scrollAccum %= 1000;

		if (moveStep == 0)
		{
			return;
		}

		if (keys[SDL_SCANCODE_LEFT])  _mapView.MoveCamera(-moveStep, 0);
		if (keys[SDL_SCANCODE_RIGHT]) _mapView.MoveCamera(moveStep, 0);
		if (keys[SDL_SCANCODE_UP])    _mapView.MoveCamera(0, -moveStep);
		if (keys[SDL_SCANCODE_DOWN])  _mapView.MoveCamera(0, moveStep);

		if (SDL_GetWindowFlags(_window.GetImpl()) & SDL_WINDOW_INPUT_FOCUS)
		{
			int mouseX = 0;
			int mouseY = 0;
			SDL_GetMouseState(&mouseX, &mouseY);
			const int edgeMargin = 10;

			if (mouseX <= edgeMargin)            _mapView.MoveCamera(-moveStep, 0);
			if (mouseX >= 1024 - edgeMargin - 1) _mapView.MoveCamera(moveStep, 0);
			if (mouseY <= edgeMargin)            _mapView.MoveCamera(0, -moveStep);
			if (mouseY >= 768 - edgeMargin - 1)  _mapView.MoveCamera(0, moveStep);
		}
	}


	void Engine::RenderFrame()
	{
		SDL_SetRenderDrawColor(_render.GetImpl(), 0, 0, 0, 255);
		SDL_RenderClear(_render.GetImpl());

		_mapView.Draw(_render, _mapData, _tilesLst, _spriteManager);

		_render.Present();
	}

	void Engine::Run()
	{
		Uint32 lastTicks = SDL_GetTicks();

		while (_eventManager.IsRunning())
		{
			Uint32 currentTicks = SDL_GetTicks();
			unsigned int dtMs = static_cast<unsigned int>(currentTicks - lastTicks);
			lastTicks = currentTicks;

			ProcessEvents();
			Update(dtMs);
			RenderFrame();
		}
	}
}
