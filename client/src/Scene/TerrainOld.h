#ifndef TERRAIN_TERRAIN_H
#define TERRAIN_TERRAIN_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Config.h>
#include <stdlib.h>
#include <Graphics/Color.h>
#include <Math/Geometry/Vector.h>
#include <Game/Index.h>
/*
////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define TERRAIN_ENTITY_NONE				0x00
#define TERRAIN_ENTITY_CHARACTER		0x01
#define TERRAIN_ENTITY_OBJECT			0x02
#define TERRAIN_ENTITY_BLOCK			0x03
#define TERRAIN_ENTITY_PARTICLE			0x04

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct Terrain
{
	struct Vector3f *		Vertices;
	UInt32					VertSize;
	UInt32					Length;
	struct Color4ub			AmbientColor;
};

struct TerrainEntity
{
	// struct Grh *	Layers;
	// struct Color4ub	Color[4];
	struct Vector3f *		Vertices;
	UInt32					VertSize;
	struct BoundingBox *	BBox;
	struct Vector3f			Position;
	// Texture coordinates?

//	union
//	{
//		struct Particle		...;
//		struct Character	...;
//		struct Object		...;
//		struct Block		...; ///< Collision detection
//	} Attributes;

	UInt32					Type;
};

void TerrainGenerate(struct * Terrain, UInt32 Size)
{
	UInt32 x, y;

	for (x = 0; x < Size; x++)
	{
		// First left vertex
		Terrain->Vertices[x + y * Size].x = (float)(x * 32);
		Terrain->Vertices[x + y * Size].y = 0;
		Terrain->Vertices[x + y * Size].z = 0;

		for (y = 0; y < Size; y++)
		{
			Terrain->Vertices[x + y * Size].x = (float)(x * 32);
			Terrain->Vertices[x + y * Size].y = 0;
			Terrain->Vertices[x + y * Size].z = (float)(y * 32) + 32;

			Terrain->Vertices[x + y * Size].x = (float)(x * 32) + 32;
			Terrain->Vertices[x + y * Size].y = 0;
			Terrain->Vertices[x + y * Size].z = (float)(x * 32);

				// Create the default coords
//				TerrainGetEntity(x, y)->Quad.v[0].x = (float)(x * 32);
//				TerrainGetEntity(x, y)->Quad.v[0].y = 0;
//				TerrainGetEntity(x, y)->Quad.v[0].z = (float)(y * 32);

//				TerrainGetEntity(x, y)->Quad.v[1].x = (float)((x + 1) * 32);
//				TerrainGetEntity(x, y)->Quad.v[1].y = 0;
//				TerrainGetEntity(x, y)->Quad.v[1].z = (float)(y * 32);

//				TerrainGetEntity(x, y)->Quad.v[2].x = (float)(x * 32);
//				TerrainGetEntity(x, y)->Quad.v[2].y = 0;
//				TerrainGetEntity(x, y)->Quad.v[2].z = (float)((y + 1) * 32);

//				TerrainGetEntity(x, y)->Quad.v[3].x = (float)((x + 1) * 32);
//				TerrainGetEntity(x, y)->Quad.v[3].y = 0;
//				TerrainGetEntity(x, y)->Quad.v[3].z = (float)((y + 1) * 32);
		}
	}
}

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Return a pointer to terrain
////////////////////////////////////////////////////////////
// struct TerrainEntity * TerrainGet();

////////////////////////////////////////////////////////////
/// Get a entity from the terrain
////////////////////////////////////////////////////////////
// struct TerrainEntity * TerrainGetEntity(UInt32 X, UInt32 Y);

////////////////////////////////////////////////////////////
/// Create a default terrain
////////////////////////////////////////////////////////////
bool TerrainCreate(UInt8 Layers, UInt32 Width, UInt32 Height);

////////////////////////////////////////////////////////////
/// Destroy the terrain
////////////////////////////////////////////////////////////
void TerrainDestroy();

////////////////////////////////////////////////////////////
/// Add a texture to the terrain
////////////////////////////////////////////////////////////
// void TerrainAddTexture(UInt32 Texture, UInt8 Layer, UInt32 X, UInt32 Y);

////////////////////////////////////////////////////////////
/// Remove a texture to the terrain
////////////////////////////////////////////////////////////
// void TerrainRemoveTexture(UInt8 Layer, UInt32 X, UInt32 Y);
*/
#endif // TERRAIN_TERRAIN_H