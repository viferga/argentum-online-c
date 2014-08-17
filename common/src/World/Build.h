/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//  A cross-platform mmorpg which keeps the original essence of
//  Argentum Online created by Pablo Ignacio Marquez (Gulfas Morgolock),
//  as combats, magics, guilds, although it has new implementations such as
//  3D graphics engine, new gameplay, and a better performance, among others.
//
//  Copyright (C) 2009-2014 Vicente Ferrer Garcia (Parra) - vic798@gmail.com
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU Affero General Public License as
//  published by the Free Software Foundation, either version 3 of the
//  License, or (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU Affero General Public License for more details.
//
//  You should have received a copy of the GNU Affero General Public License
//  along with this program.  If not, see <http://www.gnu.org/licenses/> or
//  <http://www.affero.org/oagpl.html>.
/////////////////////////////////////////////////////////////////////////////

#ifndef WORLD_BUILD_H
#define WORLD_BUILD_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Config.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define WORLD_BUILD_TYPE_BASE			0x01 << 0x00
#define WORLD_BUILD_TYPE_COLLISION		0x01 << 0x01
#define WORLD_BUILD_TYPE_PHYSICS		0x01 << 0x02
#define WORLD_BUILD_TYPE_RENDER			0x01 << 0x03
#define WORLD_BUILD_TYPE_OCCLUSION		0x01 << 0x04

#define WORLD_BUILD_NONE()				( 0x00 )

#define WORLD_BUILD_INTERFACE()			( WORLD_BUILD_TYPE_BASE )

#define WORLD_BUILD_CONTROL()			( WORLD_BUILD_INTERFACE() | WORLD_BUILD_TYPE_COLLISION | \
										WORLD_BUILD_TYPE_PHYSICS )

#define WORLD_BUILD_REPRESENTATION()	( WORLD_BUILD_CONTROL() | WORLD_BUILD_TYPE_RENDER | \
										WORLD_BUILD_TYPE_OCCLUSION )

#define WORLD_BUILD_ALL()				( WORLD_BUILD_INTERFACE() | WORLD_BUILD_CONTROL() | \
										WORLD_BUILD_REPRESENTATION() )

#ifdef APPLICATION_CLIENT
#	define WORLD_BUILD_TYPE				WORLD_BUILD_REPRESENTATION()
#elif defined(APPLICATION_SERVER)
#	define WORLD_BUILD_TYPE				WORLD_BUILD_CONTROL()
#elif defined(APPLICATION_SCENE_EDITOR)
#	define WORLD_BUILD_TYPE				WORLD_BUILD_REPRESENTATION()
#else
#	define WORLD_BUILD_TYPE				WORLD_BUILD_NONE()
#endif

#define WORLD_BUILD_CHECK(Compilation)	( (WORLD_BUILD_TYPE ^ Compilation) == 0x00 )

#define WORLD_BUILD_IS(Type)			( WORLD_BUILD_TYPE & Type != 0x00)

#define WORLD_BUILD()					( !WORLD_BUILD_CHECK(WORLD_BUILD_NONE()) && \
										( WORLD_BUILD_CHECK(WORLD_BUILD_CONTROL()) || \
										WORLD_BUILD_CHECK(WORLD_BUILD_REPRESENTATION()) || \
										WORLD_BUILD_CHECK(WORLD_BUILD_ALL()) ))

#endif // WORLD_BUILD_H
