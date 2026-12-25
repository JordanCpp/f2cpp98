// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#ifndef FALLOUT_ENGINE_HPP
#define FALLOUT_ENGINE_HPP

#include <Media/Media.hpp>
#include <Fallout/DatManager.hpp>
#include <Fallout/PalReader.hpp>
#include <Fallout/FrmReader.hpp>
#include <Fallout/SpriteManager.hpp>
#include <Fallout/LstReader.hpp>
#include <Fallout/MapReader.hpp>
#include <Fallout/MapView.hpp>
#include <Fallout/ProtoManager.hpp>
#include <Fallout/GameHud.hpp>
#include <Fallout/FalloutTheme.hpp>

namespace Fallout
{
	class Engine
	{
	private:
		Media::Window       _window;
		Media::Render       _render;
		Media::EventManager _eventManager;
		DatManager          _datManager;
		Palette             _palette;
		FrmReader           _frmReader;
		SpriteManager       _spriteManager;
		LstFile             _tilesLst;
		MapData             _mapData;
		MapView             _mapView;
		FrmIdResolver       _frmResolver;
		ProtoManager        _protoManager;
		MapReader           _mapReader;

		Media::FontManager  _fontManager;
		Media::TextManager  _textManager;
		FalloutTheme        _theme;
		GameHud             _hud;

		Engine(const Engine&);
		Engine& operator=(const Engine&);

		void ProcessEvents();
		void Update(unsigned int dtMs);
		void RenderFrame();
	public:
		Engine();
		~Engine();
		void Run();
		bool LoadMap(const std::string& mapPath);
	};
}

#endif
