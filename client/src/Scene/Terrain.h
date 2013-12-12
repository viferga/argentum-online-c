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

#ifndef SCENE_TERRAIN_H
#define SCENE_TERRAIN_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Scene/Patch.h>
#include <Scene/Camera.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define TERRAIN_BUILD_STAGE_IDLE			0x00	//< check for the need to begin building
#define TERRAIN_BUILD_STAGE_CLEAR			0x01	//< reset the mesh
#define TERRAIN_BUILD_STAGE_ROAM			0x02	//< 
#define TERRAIN_BUILD_STAGE_TEXTURES		0x03	//<
#define TERRAIN_BUILD_STAGE_COMPILE			0x04	//< build the final glList
#define TERRAIN_BUILD_STAGE_WAIT_FOR_FADE	0x05	//<
#define TERRAIN_BUILD_STAGE_DONE			0x06	//<

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct TerrainType
{
	uint32					Index;				//< Terrain id (%d.raw)
	uint32					BuildStage;			//< Current building state

	uint8 *					HeightMap;			//< Height field
	uint32					SizeMap;			//< Map size

	struct TrianglePoolType TrianglePool;		//< Triangle manager
	uint32					TriangleDesired;	//< Desired number of binary triangle tessellations per frame

	uint32					FrameVariance;		//< Beginning frame varience
	uint32					VarianceDepth;		//< Should be near to sqrt(PatchSize) + 1

	struct PatchType *		Patches;			//< Patch table
	uint32					PatchCount;			//< Number of patches
	uint32					PatchSize;			//< Size of a patch (SizeMap / PatchCount)

	struct Coord2f *		ZoneCoord;			//< Coordinates of patches
	float *					Hypotenuse;			//< Precomputed hypotenuses

	struct CameraType *		ViewPoint;			//< Attached camera
};

////////////////////////////////////////////////////////////
/// Initialize all patches
////////////////////////////////////////////////////////////
struct TerrainType * TerrainCreate();

////////////////////////////////////////////////////////////
/// Destroy the terrain
////////////////////////////////////////////////////////////
void TerrainDestroy(struct TerrainType * Terrain);

////////////////////////////////////////////////////////////
/// Initializes the terrain
////////////////////////////////////////////////////////////
bool TerrainInitialize(struct TerrainType * Terrain, char * Path);

////////////////////////////////////////////////////////////
/// Get the proper height from an entity
////////////////////////////////////////////////////////////
float TerrainGetHeight(struct TerrainType * Terrain, uint32 x, uint32 y);

////////////////////////////////////////////////////////////
/// Attach view point to the terrain
////////////////////////////////////////////////////////////
void TerrainAttachCamera(struct TerrainType * Terrain, struct CameraType * Camera);

////////////////////////////////////////////////////////////
/// Reset all patches, recompute variance if needed
////////////////////////////////////////////////////////////
void TerrainReset(struct TerrainType * Terrain);

////////////////////////////////////////////////////////////
/// Create an approximate mesh of the terrain
////////////////////////////////////////////////////////////
void TerrainTessellate(struct TerrainType * Terrain);

////////////////////////////////////////////////////////////
/// Render each patch of the terrain and adjust the frame variance
////////////////////////////////////////////////////////////
void TerrainRender(struct TerrainType * Terrain);

////////////////////////////////////////////////////////////
/// Update terrain
////////////////////////////////////////////////////////////
void TerrainUpdate(struct TerrainType * Terrain, float ElapsedTime);

#endif // SCENE_TERRAIN_H
