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

#ifndef	WORLD_TERRAIN_BASE_H
#define WORLD_TERRAIN_BASE_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <World/Entity.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define TERRAIN_PATCH_LEVEL_INVALID  UINTEGER_MAX_RANGE
#define TERRAIN_NODES_SIZE_INVALID   UINTEGER_MAX_RANGE

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct ComponentTerrainBaseType
{
    // ... implement our custom base type, implicit on base attributes

	void * TODO;
};

extern const struct ComponentImplType ComponentTerrainBaseImpl;

struct TerrainPatchBaseData
{
	uinteger						Level;					//< Patch mip level
	float							ViewPointDistance;		//< Perpendicular distance to viewpoint
};

struct TerrainComponentBaseData
{
    uinteger                        Index;                  //< Index of the current terrain
	uint8 *							HeightMap;				//< Height map data
	uinteger						HeightMapSize;			//< Height map size (2 ^ n)
	uinteger						PatchSize;				//< Patch size (2 ^ p)
	uinteger						HeightMapTile;			//< Tiles in xy height map
	uinteger						PatchTile;				//< Patches per heightmap side
	uinteger						Levels;					//< Number of levels in a patch
	struct Vector3f					Scale;					//< Scale vector
	float							ErrorMetric;			//< Patch screen error
	struct TerrainPatchBaseData *	Patches;				//< Patches of terrain
	integer *						Quadtree;				//< Implicit quadtree
    uint8 *                         Data;                   //< Memory block for terrain base
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize base components
////////////////////////////////////////////////////////////
bool TerrainFactoryInitializeBase();

////////////////////////////////////////////////////////////
/// Destroy base component pool of terrain factory
////////////////////////////////////////////////////////////
void TerrainFactoryDestroyBase();

////////////////////////////////////////////////////////////
/// Create a base component of a terrain
////////////////////////////////////////////////////////////
struct EntityType * TerrainBaseCreate(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Initialize base terrain properties
////////////////////////////////////////////////////////////
struct EntityType * TerrainBaseInitialize(struct EntityType * Entity, struct Vector3f * Scale/*,  ... */);

////////////////////////////////////////////////////////////
/// Destroy a terrain base component
////////////////////////////////////////////////////////////
void TerrainBaseDestroy(struct EntityType * Entity);

#endif // WORLD_TERRAIN_BASE_H
