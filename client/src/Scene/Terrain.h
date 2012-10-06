#ifndef SCENE_TERRAIN_H
#define SCENE_TERRAIN_H

#include <Scene/Patch.h>
#include <Scene/Camera.h>

struct TerrainType
{
	uint32 Index;
	uint8 * HeightMap;
	struct TrianglePoolType TrianglePool;
	struct PatchType Patches[PATCHES_PER_SIDE][PATCHES_PER_SIDE];
	struct Vector3f Scale;
};

////////////////////////////////////////////////////////////
/// Initialize all patches
////////////////////////////////////////////////////////////
bool TerrainCreate(struct TerrainType * Terrain);

////////////////////////////////////////////////////////////
/// Destroy the terrain
////////////////////////////////////////////////////////////
void TerrainDestroy(struct TerrainType * Terrain);

////////////////////////////////////////////////////////////
/// Reset all patches, recompute variance if needed
////////////////////////////////////////////////////////////
void TerrainReset(struct TerrainType * Terrain, struct CameraType * Camera);

////////////////////////////////////////////////////////////
/// Create an approximate mesh of the terrain
////////////////////////////////////////////////////////////
void TerrainTessellate(struct TerrainType * Terrain, struct CameraType * Camera);

////////////////////////////////////////////////////////////
/// Render each patch of the terrain and adjust the frame variance
////////////////////////////////////////////////////////////
void TerrainRender(struct TerrainType * Terrain);

void TerrainUpdate(struct TerrainType * Terrain, struct CameraType * Camera);

#endif // SCENE_TERRAIN_H