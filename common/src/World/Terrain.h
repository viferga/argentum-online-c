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
#include <Math/Geometry/Vector.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
#if WORLD_BUILD_IS(WORLD_BUILD_TYPE_BASE)

	struct TerrainPatchType
	{
		// ...
		void * TODO;
	};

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

#endif

////////////////////////////////////////////////////////////
// Terrain includes
////////////////////////////////////////////////////////////
#if WORLD_BUILD_IS(WORLD_BUILD_TYPE_COLLISION)
#	include <World/TerrainCollision.h>
#endif

#if WORLD_BUILD_IS(WORLD_BUILD_TYPE_PHYSICS)
//#	include <World/TerrainPhysics.h>
	struct TerrainPhysicsType
	{
		void * TODO;
	};
#endif

#if WORLD_BUILD_IS(WORLD_BUILD_TYPE_RENDER)
#	include <World/TerrainRender.h>
#endif

#if WORLD_BUILD_IS(WORLD_BUILD_TYPE_OCCLUSION)
#	include <World/TerrainOcclusion.h>
#endif

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
#if WORLD_BUILD_CHECK(WORLD_BUILD_INTERFACE()) || \
	WORLD_BUILD_CHECK(WORLD_BUILD_CONTROL()) || \
	WORLD_BUILD_CHECK(WORLD_BUILD_REPRESENTATION())

	struct TerrainInterfaceType
	{
		struct TerrainType			Terrain;
	};

#endif

#if WORLD_BUILD_CHECK(WORLD_BUILD_CONTROL()) || \
	WORLD_BUILD_CHECK(WORLD_BUILD_REPRESENTATION())

	struct TerrainControlType
	{
		struct TerrainInterfaceType	Base;
		struct TerrainCollisionType Collision;
		struct TerrainPhysicsType	Physics;
	};

#endif

#if WORLD_BUILD_CHECK(WORLD_BUILD_REPRESENTATION())

	struct TerrainRepresentationType
	{
		struct TerrainControlType	Control;
		struct TerrainRenderType	Render;
		struct TerrainOcclusionType Occlusion;
	};

#endif

////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////
#if WORLD_BUILD_CHECK(WORLD_BUILD_INTERFACE())
#	define SIZEOF_TERRAIN		(sizeof(struct TerrainInterfaceType))
#	define OFFSET_OF_TERRAIN	(OffsetOf(struct TerrainInterfaceType, Terrain))
#	define TerrainBase(Terrain)	(struct TerrainInterfaceType *)(((int8*)Terrain) - OFFSET_OF_TERRAIN)
#elif WORLD_BUILD_CHECK(WORLD_BUILD_CONTROL())
#	define SIZEOF_TERRAIN		(sizeof(struct TerrainControlType))
#	define OFFSET_OF_BASE		(OffsetOf(struct TerrainControlType, Base))
#	define OFFSET_OF_TERRAIN	(OFFSET_OF_BASE + OffsetOf(struct TerrainInterfaceType, Terrain))
#	define OFFSET_OF_COLLISION	(OffsetOf(struct TerrainControlType, Collision))
#	define OFFSET_OF_PHYSICS	(OffsetOf(struct TerrainControlType, Physics))
#	define TerrainBase(Terrain)	(struct TerrainControlType *)(((int8*)Terrain) - OFFSET_OF_TERRAIN)
#elif WORLD_BUILD_CHECK(WORLD_BUILD_REPRESENTATION())
#	define SIZEOF_TERRAIN		(sizeof(struct TerrainRepresentationType))
#	define OFFSET_OF_CONTROL	(OffsetOf(struct TerrainRepresentationType, Control))
#	define OFFSET_OF_RENDER		(OffsetOf(struct TerrainRepresentationType, Render))
#	define OFFSET_OF_OCCLUSION	(OffsetOf(struct TerrainRepresentationType, Occlusion))
#	define OFFSET_OF_BASE		(OFFSET_OF_CONTROL + OffsetOf(struct TerrainControlType, Base))
#	define OFFSET_OF_COLLISION	(OFFSET_OF_CONTROL + OffsetOf(struct TerrainControlType, Collision))
#	define OFFSET_OF_PHYSICS	(OFFSET_OF_CONTROL + OffsetOf(struct TerrainControlType, Collision))
#	define OFFSET_OF_TERRAIN	(OFFSET_OF_CONTROL + OFFSET_OF_BASE + OffsetOf(struct TerrainInterfaceType, Terrain))
#	define TerrainBase(Terrain)	(struct TerrainRepresentationType *)(((int8*)Terrain) - OFFSET_OF_TERRAIN)
#else
#	define TerrainBase(Terrain)	(Terrain)
#endif

#if WORLD_BUILD_CHECK(WORLD_BUILD_INTERFACE()) || \
	WORLD_BUILD_CHECK(WORLD_BUILD_CONTROL()) || \
	WORLD_BUILD_CHECK(WORLD_BUILD_REPRESENTATION())
//	Nothing here by now (there is only one attribute in TerrainBaseType
//	so, no need to access Terrain -> Terrain)
#endif

#if WORLD_BUILD_CHECK(WORLD_BUILD_CONTROL()) || \
	WORLD_BUILD_CHECK(WORLD_BUILD_REPRESENTATION())
#	define TerrainCollision(Terrain)	(struct TerrainCollisionType *)(((int8*)Terrain) - \
										OFFSET_OF_TERRAIN + OffsetOf(struct TerrainControlType, Collision))

#	define TerrainPhysics(Terrain)		(struct TerrainPhysicsType *)(((int8*)Terrain) - \
										OFFSET_OF_TERRAIN + OffsetOf(struct TerrainControlType, Physics))
#endif

#if WORLD_BUILD_CHECK(WORLD_BUILD_REPRESENTATION())
#	define TerrainRender(Terrain)		(struct TerrainRenderType *)(((int8*)Terrain) - \
										OFFSET_OF_TERRAIN + OffsetOf(struct TerrainRepresentationType, Render))

#	define TerrainOcclusion(Terrain)	(struct TerrainOcclusionType *)(((int8*)Terrain) - \
										OFFSET_OF_TERRAIN + OffsetOf(struct TerrainRepresentationType, Occlusion))
#endif

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create a terrain
////////////////////////////////////////////////////////////
struct TerrainType * TerrainCreate();

#endif // WORLD_TERRAIN_H
