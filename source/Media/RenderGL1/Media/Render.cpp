// SPDX-License-Identifier: GPL-3.0-or-later Copyright (C) 2026-present Evgeny Zoshchuk (JordanCpp)

#include <SDL.h>
#include <stdexcept>
#include <SDL_opengl.h>
#include <Media/Render.hpp>
#include <Media/Texture.hpp>

using namespace Media;

SDL_GLContext Render::GetImpl()
{
	return _context;
}

void Render::Setup2DProjection()
{
	int width = 0;
	int height = 0;
	SDL_GetWindowSize(_window.GetImpl(), &width, &height);

	glViewport(0, 0, width, height);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0.0, static_cast<GLdouble>(width), static_cast<GLdouble>(height), 0.0, -1.0, 1.0);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

Render::Render(Window& window) :
	_window(window),
	_context(NULL)
{
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 1);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

	_context = SDL_GL_CreateContext(_window.GetImpl());
	if (!_context)
	{
		throw std::runtime_error(SDL_GetError());
	}

	SDL_GL_MakeCurrent(_window.GetImpl(), _context);
	SDL_GL_SetSwapInterval(1);

	glDisable(GL_DEPTH_TEST);
	glDisable(GL_LIGHTING);
	glDisable(GL_CULL_FACE);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	Setup2DProjection();
}

Render::~Render()
{
	if (_context)
	{
		SDL_GL_DeleteContext(_context);
		_context = NULL;
	}
}

void Render::Present()
{
	SDL_GL_SwapWindow(_window.GetImpl());
}

void Render::Draw(Texture* texture, const Vec2i& dstPos, const Vec2i& dstSize, const Vec2i& srcPos, const Vec2i& srcSize)
{
	if (!texture)
	{
		return;
	}

	Vec2i texSize = texture->GlSize();
	if (texSize.x <= 0 || texSize.y <= 0)
	{
		return;
	}

	GLfloat u0 = static_cast<GLfloat>(srcPos.x) / static_cast<GLfloat>(texSize.x);
	GLfloat v0 = static_cast<GLfloat>(srcPos.y) / static_cast<GLfloat>(texSize.y);
	GLfloat u1 = static_cast<GLfloat>(srcPos.x + srcSize.x) / static_cast<GLfloat>(texSize.x);
	GLfloat v1 = static_cast<GLfloat>(srcPos.y + srcSize.y) / static_cast<GLfloat>(texSize.y);

	GLfloat x0 = static_cast<GLfloat>(dstPos.x);
	GLfloat y0 = static_cast<GLfloat>(dstPos.y);
	GLfloat x1 = static_cast<GLfloat>(dstPos.x + dstSize.x);
	GLfloat y1 = static_cast<GLfloat>(dstPos.y + dstSize.y);

	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, texture->GetImpl());
	glColor4ub(255, 255, 255, 255);

	glBegin(GL_QUADS);
	glTexCoord2f(u0, v0); glVertex2f(x0, y0);
	glTexCoord2f(u1, v0); glVertex2f(x1, y0);
	glTexCoord2f(u1, v1); glVertex2f(x1, y1);
	glTexCoord2f(u0, v1); glVertex2f(x0, y1);
	glEnd();

	glDisable(GL_TEXTURE_2D);
}

void Render::Draw(Texture* texture, const Vec2i& dstPos)
{
	Draw(texture, dstPos, texture->Size(), Vec2i(0, 0), texture->Size());
}

void Render::Clear(const Color& color)
{
	Setup2DProjection();

	glClearColor(
		static_cast<GLclampf>(color.r) / 255.0f,
		static_cast<GLclampf>(color.g) / 255.0f,
		static_cast<GLclampf>(color.b) / 255.0f,
		static_cast<GLclampf>(color.a) / 255.0f
	);
	glClear(GL_COLOR_BUFFER_BIT);
}

void Render::FillRect(const Vec2i& pos, const Vec2i& size, const Color& color)
{
	GLfloat x0 = static_cast<GLfloat>(pos.x);
	GLfloat y0 = static_cast<GLfloat>(pos.y);
	GLfloat x1 = static_cast<GLfloat>(pos.x + size.x);
	GLfloat y1 = static_cast<GLfloat>(pos.y + size.y);

	glDisable(GL_TEXTURE_2D);
	glColor4ub(color.r, color.g, color.b, color.a);

	glBegin(GL_QUADS);
	glVertex2f(x0, y0);
	glVertex2f(x1, y0);
	glVertex2f(x1, y1);
	glVertex2f(x0, y1);
	glEnd();
}

void Render::DrawRect(const Vec2i& pos, const Vec2i& size, const Color& color)
{
	GLfloat x0 = static_cast<GLfloat>(pos.x) + 0.5f;
	GLfloat y0 = static_cast<GLfloat>(pos.y) + 0.5f;
	GLfloat x1 = static_cast<GLfloat>(pos.x + size.x) - 0.5f;
	GLfloat y1 = static_cast<GLfloat>(pos.y + size.y) - 0.5f;

	glDisable(GL_TEXTURE_2D);
	glColor4ub(color.r, color.g, color.b, color.a);

	glBegin(GL_LINE_LOOP);
	glVertex2f(x0, y0);
	glVertex2f(x1, y0);
	glVertex2f(x1, y1);
	glVertex2f(x0, y1);
	glEnd();
}
