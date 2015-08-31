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

#ifndef WORLD_CAMERA_H
#define WORLD_CAMERA_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <World/Build.h>
#include <World/Entity.h>

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_BASE)
#	include <World/CameraBase.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_TRANSFORM)
#	include <World/CameraTransform.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_COLLISION)
#	include <World/CameraCollision.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_PHYSICS)
#	include <World/CameraPhysics.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
#	include <World/CameraRender.h>
#endif

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize component pool of camera factory
////////////////////////////////////////////////////////////
bool CameraFactoryInitialize();

////////////////////////////////////////////////////////////
/// Get camera factory instance
////////////////////////////////////////////////////////////
struct EntityFactoryType * CameraFactoryGet();

////////////////////////////////////////////////////////////
/// Destroy component pool of camera factory
////////////////////////////////////////////////////////////
void CameraFactoryDestroy();

////////////////////////////////////////////////////////////
/// Create a camera
////////////////////////////////////////////////////////////
struct EntityType * CameraCreate(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Destroy a camera
////////////////////////////////////////////////////////////
void CameraDestroy(struct EntityType * Entity);

#endif // WORLD_CAMERA_H
