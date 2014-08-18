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

#ifndef	WORLD_TERRAIN_OCCLUSION_H
#define WORLD_TERRAIN_OCCLUSION_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Vector.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct TerrainOcclusionNode
{
	struct Vector2i					Start;
	struct Vector2i					Position;
	float							Gradient;
	struct TerrainOcclusionNode *	Next;
};

struct TerrainOcclusionType
{
	uinteger						Sectors;
	uinteger						SubSectors;
	float *							SectorTrigTable;
	float *							SubSectorTrigTable;
	uinteger						MaxPoints;
	integer *						Points;
	integer	*						HorizonPoints;
	uinteger						NodeCount;
	struct TerrainOcclusionNode *	NodeList;
	uinteger						AveragePointsRequired;
	uinteger						MaxPointsRequired;
};

struct TerrainOcclusionResourceStreamType
{
	bool (*Load)(struct TerrainOcclusionType * Occlusion, uinteger Id);
	bool (*Store)(struct TerrainOcclusionType * Occlusion, uinteger Id);
};

////////////////////////////////////////////////////////////
// Terrain include
////////////////////////////////////////////////////////////
#include <World/Terrain.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

void TerrainOcclusionBuildTrigTables(struct TerrainOcclusionType * Occlusion);

void TerrainOcclusionPerpProject(struct TerrainOcclusionType * Occlusion, struct Vector2i * Point,
								 uinteger Sector, struct Vector2i * Result);

void TerrainOcclusionFindHorizon(struct TerrainType * Terrain, struct Vector3i * Point, struct Vector2i * Direction,
								 float * Distance, float * Elevation, struct Vector3i * Coordinates);

void TerrainOcclusionFindSectorHorizon(struct TerrainType * Terrain, struct Vector3i * Point,
									   uinteger Sector, float * Distance, float * Elevation,
									   struct Vector3i * MinHorizonPoint);

void TerrainOcclusionCalcHorizonPoints(struct TerrainType * Terrain, struct Vector2i * Point, uinteger Sector);

void TerrainOcclusionBuildList(struct TerrainType * Terrain, struct Vector2i * Point, integer * OcclusionPoints);

uinteger TerrainOcclusionMergeRegions(struct TerrainType * Terrain, struct Vector2i * Point,
									  integer * OcclusionPoints);

void TerrainOcclusionMergePatchRegions(struct TerrainType * Terrain, integer ** OcclusionPatchPoints,
									   integer * OcclusionPoints);

void TerrainOcclusionGenerateQuadtree(struct TerrainType * Terrain, uinteger Level,
									  struct Vector2f);

#endif // WORLD_TERRAIN_OCCLUSION_H
