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


////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct TerrainPatchType;

struct TerrainType
{
	uinteger					HeightMapSize;			//< Height map size (2^n)
	uinteger					PatchSize;				//< Patch size (2^p)
	uinteger					HeightMapTile;			//< Tiles in xy height map
	uinteger					PatchTile;				//< Patches per heightmap side
	uinteger					Levels;					//< Number of levels in a patch
	struct Vector3f				Scale;					//< Scale vector
	float						ErrorMetric;			//< Patch screen error
	uint8 *						HeightMap;				//< Height map data
	uint8 *						Data;					//< Data memory chunk
	struct TerrainPatchType		Patches;				//< Patches of terrain
	integer *					Quadtree;				//< Implicit quadtree
};

////////////////////////////////////////////////////////////
// Terrain includes
////////////////////////////////////////////////////////////
#if WORLD_BUILD_CHECK(WORLD_BUILD_COLLISION)
#	include <World/TerrainCollision.h>
#endif

#if WORLD_BUILD_CHECK(WORLD_BUILD_RENDER)
#	include <World/TerrainRender.h>
#endif

#if WORLD_BUILD_CHECK(WORLD_BUILD_OCCLUSION)
#	include <World/TerrainOcclusion.h>
#endif

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct TerrainControlType
{
	struct TerrainType			Terrain;
	struct TerrainCollisionType Collision;
	struct TerrainPhysicsType	Physics;
};

struct TerrainRepresentationType
{
	struct TerrainControlType	Control;
	struct TerrainRenderType	Render;
	struct TerrainOcclusionType Occlusion;
};

#if WORLD_BUILD_CONTROL()
#	define SIZEOF_TERRAIN() (sizeof(struct TerrainControlType))
#else if WORLD_BUILD_REPRESENTATION()
#	define SIZEOF_TERRAIN() (sizeof(struct TerrainRepresentationType))
#endif

////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////
#if WORLD_BUILD_CONTROL()
#	define TerrainBase(Terrain)		(struct TerrainControlType *)(Terrain)
#else if WORLD_BUILD_REPRESENTATION()
#	define TerrainBase(Terrain)		(struct TerrainRepresentationType *)(Terrain)
#else
#	define TerrainBase(Terrain)		(Terrain)
#endif

// @todo: improve it with sizeoffset

#define TerrainCollision(Terrain)	(struct TerrainCollisionType *)(((uint8 *)Terrain) + sizeof(struct TerrainType))

#define TerrainPhysics(Terrain)		(struct TerrainPhysicsType *)(((uint8 *)Terrain) + \
									sizeof(struct TerrainType) + sizeof(struct TerrainCollision))

#define TerrainRender(Terrain)		(struct TerrainRenderType *)(((uint8 *)Terrain) + \
									sizeof(struct TerrainControlType))

#define TerrainOcclusion(Terrain)	(struct TerrainRenderType *)(((uint8 *)Terrain) + \
									sizeof(struct TerrainControlType) + sizeof(struct TerrainRenderType))

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create a terrain
////////////////////////////////////////////////////////////
struct TerrainType * TerrainCreate();

#endif // WORLD_TERRAIN_H
