// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <stdexcept>
#include <vector>
#include <Media/Utils.hpp>
#include <Fallout/Engine.hpp>

namespace Fallout
{
	Engine::Engine() :
		_window(Media::Vec2i(1024, 768), "Fallout 2 Engine"),
		_render(_window),
		_spriteManager(_render, _datManager, _palette, _frmReader),
		_mapView(_window.Size(), _frmResolver),
		_protoManager(_datManager),
		_mapReader(_protoManager),
		_textManager(_render, _fontManager),
		_hud(*this, _textManager, _mapView)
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
		_frmResolver.Init(_datManager);

		_hud.Init(_datManager);

		const std::string startMap = "maps/kladwtwn.map";
		if (!LoadMap(startMap))
		{
			throw std::runtime_error("Failed to load " + startMap);
		}
		_hud.SetActiveMap(startMap);
	}

	Engine::~Engine()
	{
	}

	void Engine::ProcessEvents()
	{
		Media::Event event;
		while (_eventManager.GetEvent(event))
		{
			if (_hud.HandleEvent(event))
			{
				continue;
			}

			if (event.Type == Media::IsEventQuit)
			{
				_eventManager.StopEvent();
			}
		}
	}

	void Engine::Update(unsigned int dtMs)
	{
		_hud.Update(dtMs);

		static bool rWasDown = false;
		bool rDown = _eventManager.IsKeyDown(Media::KeyR);
		if (rDown && !rWasDown)
		{
			_mapView.SetShowRoofs(!_mapView.GetShowRoofs());
		}
		rWasDown = rDown;

		if (_eventManager.IsKeyDown(Media::Key1)) _mapView.SetElevation(0);
		if (_eventManager.IsKeyDown(Media::Key2)) _mapView.SetElevation(1);
		if (_eventManager.IsKeyDown(Media::Key3)) _mapView.SetElevation(2);

		static unsigned int scrollAccum = 0;
		const unsigned int scrollSpeed = 600;
		scrollAccum += scrollSpeed * dtMs;
		int moveStep = static_cast<int>(scrollAccum / 1000);
		scrollAccum %= 1000;

		if (moveStep > 0)
		{
			if (_eventManager.IsKeyDown(Media::KeyLeft))  _mapView.MoveCamera(-moveStep, 0);
			if (_eventManager.IsKeyDown(Media::KeyRight)) _mapView.MoveCamera(moveStep, 0);
			if (_eventManager.IsKeyDown(Media::KeyUp))    _mapView.MoveCamera(0, -moveStep);
			if (_eventManager.IsKeyDown(Media::KeyDown))  _mapView.MoveCamera(0, moveStep);

			if (_window.HasFocus())
			{
				Media::Vec2i mousePos = _eventManager.GetMousePos();
				const Media::Vec2i& winSize = _window.Size();
				const int edgeMargin = 10;

				if (mousePos.x <= edgeMargin)                   _mapView.MoveCamera(-moveStep, 0);
				if (mousePos.x >= winSize.x - edgeMargin - 1)   _mapView.MoveCamera(moveStep, 0);
				if (mousePos.y <= edgeMargin)                   _mapView.MoveCamera(0, -moveStep);
				if (mousePos.y >= winSize.y - edgeMargin - 1)   _mapView.MoveCamera(0, moveStep);
			}
		}
	}

	void Engine::RenderFrame()
	{
		_render.Clear();
		_mapView.Draw(_render, _mapData, _tilesLst, _spriteManager);
		_hud.Render(_render);
		_render.Present();
	}

	void Engine::Run()
	{
		unsigned int lastTicks = Media::GetTicks();

		while (_eventManager.IsRunning())
		{
			unsigned int currentTicks = Media::GetTicks();
			unsigned int dtMs = currentTicks - lastTicks;
			lastTicks = currentTicks;

			ProcessEvents();
			Update(dtMs);
			RenderFrame();
		}
	}

	bool Engine::LoadMap(const std::string& mapPath)
	{
		std::vector<unsigned char> mapBuf;
		if (!_datManager.ReadFile(mapPath, mapBuf) || !_mapReader.ReadFromBuffer(mapBuf, _mapData))
		{
			return false;
		}

		_mapView.SetElevation(_mapData.defaultElevation);
		_mapView.CenterOnHex(_mapData.defaultHex);
		return true;
	}

}
