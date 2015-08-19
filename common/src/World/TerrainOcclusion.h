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
#include <World/Entity.h>
#include <Math/Geometry/Vector.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
extern const struct ComponentRenderType ComponentTerrainOcclusionAttr;

extern const struct ComponentImplType ComponentTerrainOcclusionImpl;

struct TerrainOcclusionNode
{
	struct Vector2i					Start;
	struct Vector2i					Position;
	float							Gradient;
	struct TerrainOcclusionNode *	Next;
};

struct TerrainComponentOcclusionData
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

/*
struct TerrainOcclusionResourceStreamType
{
	bool (*Load)(struct TerrainOcclusionType * Occlusion, uinteger Id);
	bool (*Store)(struct TerrainOcclusionType * Occlusion, uinteger Id);
};
*/

// TODO: lets see what functions are private and what not, in order to make
//          them opaque and also to speedup the calls avoiding to pass the entity
//          by arguments, and passing directly the pointer to the component if need

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize occlusion components
////////////////////////////////////////////////////////////
bool TerrainFactoryInitializeOcclusion();

////////////////////////////////////////////////////////////
/// Destroy occlusion component pool of terrain factory
////////////////////////////////////////////////////////////
void TerrainFactoryDestroyOcclusion();

////////////////////////////////////////////////////////////
/// Create a occlusion component of a terrain
////////////////////////////////////////////////////////////
struct EntityType * TerrainOcclusionCreate(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Initialize terrain occlusion properties
////////////////////////////////////////////////////////////
struct EntityType * TerrainOcclusionInitialize(struct EntityType * Entity /*, ... */);

////////////////////////////////////////////////////////////
/// Destroy a terrain occlusion component
////////////////////////////////////////////////////////////
void TerrainOcclusionDestroy(struct EntityType * Entity);









////////////////////////////////////////////////////////////
///	Build sector and sub-sector sine & cosine tables
///
///	Sine and cosine are the sector plane coefficients
///	defined by:
///
///		Ax + By + Cz + D = 0
///
///	where C = D = 0; A = sin(Theta); B = -cos(Theta) and
///	Theta is the angle between the plane and the X axis
////////////////////////////////////////////////////////////
void TerrainOcclusionBuildTrigTables(struct TerrainComponentOcclusionData * Occlusion);

////////////////////////////////////////////////////////////
///	Perpendicular project a 3D point into a 2D point
///	in the plane of a specified sector
////////////////////////////////////////////////////////////
void TerrainOcclusionPerpProject(struct TerrainComponentOcclusionData * Occlusion, struct Vector3i * Point,
								 uinteger Sector, struct Vector2i * Result);

////////////////////////////////////////////////////////////
///	Find the horizon point for a point in specified direction
///	using a Bresenham type DDA walk down the center of the
///	sub-sector, so there may be undersampling artifacts
///	if the sub - sectors are too wide
///
///	Returns the distance, elevation and coordinates of the
///	horizon
///
///	Assuming that heightmap is repeated in x-y so that the
///	view at the right edge of the heightmap wraps back to
///	the left edge, etc. and the heightmap size is power of two
////////////////////////////////////////////////////////////
void TerrainOcclusionFindHorizon(struct EntityType * Entity, struct Vector3i * Point, struct Vector2i * Direction,
								 float * Distance, float * Elevation, struct Vector3i * Coordinates);

////////////////////////////////////////////////////////////
///	Find the minimum horizon point for a point in a sector
///
/// Returns horizon distance, elevation and coordinates
////////////////////////////////////////////////////////////
void TerrainOcclusionFindSectorHorizon(struct EntityType * Entity, struct Vector3i * Point,
									   uinteger Sector, float * Distance, float * Elevation,
									   struct Vector3i * MinHorizonPoint);

////////////////////////////////////////////////////////////
///	For each point in a patch for sector calculate and store
///	the perpendicular projection of the point and minimum
///	horizon point onto the sectors plane
///
///	The patch is defined by the 2D point and the patch size
///	The result is stored into TerrainOcclusion HorizonPoints
////////////////////////////////////////////////////////////
void TerrainOcclusionCalcHorizonPoints(struct EntityType * Entity, struct Vector2i * Point, uinteger Sector);

void TerrainOcclusionBuildList(struct EntityType * Entity, struct Vector2i * Point, integer * OcclusionPoints);

uinteger TerrainOcclusionMergeRegions(struct EntityType * Entity, struct Vector2i * Point,
									  integer * OcclusionPoints);

void TerrainOcclusionMergePatchRegions(struct EntityType * Entity, integer ** OcclusionPatchPoints,
									   integer * OcclusionPoints);

void TerrainOcclusionGenerateQuadtree(struct EntityType * Entity, uinteger Level,
									  struct Vector2f);

#endif // WORLD_TERRAIN_OCCLUSION_H
