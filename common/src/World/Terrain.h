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

#ifndef	WORLD_TERRAIN_H
#define WORLD_TERRAIN_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <World/Build.h>
#include <World/Entity.h>

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_BASE)
#	include <World/TerrainBase.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_TRANSFORM)
#	include <World/TerrainTransform.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_COLLISION)
#	include <World/TerrainCollision.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_PHYSICS)
#	include <World/TerrainPhysics.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
#	include <World/TerrainRender.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_OCCLUSION)
#	include <World/TerrainOcclusion.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_SOUND)
#	include <World/TerrainSound.h>
#endif

////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Implicit quadtree related macros
////////////////////////////////////////////////////////////
#define TerrainQuadtreeBottomLeft(Node)				(((Node) << 2) + 1)
#define TerrainQuadtreeBottomRight(Node)				(((Node) << 2) + 2)
#define TerrainQuadtreeTopLeft(Node)					(((Node) << 2) + 3)
#define TerrainQuadtreeTopRight(Node)					(((Node) << 2) + 4)

#define TerrainQuadtreeGetClipFlags(Node)				((Node) & UINTEGER_SUFFIX(0x000000FF))
#define TerrainQuadtreeGetMinZ(Node)					(((Node) >> 8) & UINTEGER_SUFFIX(0x000000FF))
#define TerrainQuadtreeGetMaxZ(Node)					(((Node) >> 16) & UINTEGER_SUFFIX(0x000000FF))

#define TerrainQuadtreeSetClipFlags(Node, Flags)		(((Node) & UINTEGER_SUFFIX(0xFFFFFF00)) | (Flags))
#define TerrainQuadtreeSetMinZ(Node, MinZ)			(((Node) & UINTEGER_SUFFIX(0xFFFF00FF)) | (MinZ) << 8)
#define TerrainQuadtreeSetMaxZ(Node, MaxZ)			(((Node) & UINTEGER_SUFFIX(0xFF00FFFF)) | (MaxZ) << 16)

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize component pool of terrain factory
////////////////////////////////////////////////////////////
bool TerrainFactoryInitialize();

////////////////////////////////////////////////////////////
/// Get terrain factory instance
////////////////////////////////////////////////////////////
struct EntityFactoryType * TerrainFactoryGet();

////////////////////////////////////////////////////////////
/// Destroy component pool of terrain factory
////////////////////////////////////////////////////////////
void TerrainFactoryDestroy();

////////////////////////////////////////////////////////////
/// Create a terrain
////////////////////////////////////////////////////////////
struct EntityType * TerrainCreate(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Destroy a terrain
////////////////////////////////////////////////////////////
void TerrainDestroy(struct EntityType * Entity);

#endif // WORLD_TERRAIN_H
