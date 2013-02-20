////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Terrain/Terrain.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
/*struct TerrainEntity *	Terrain;
UInt32					TerrainWidth;
UInt32					TerrainHeight;
UInt32					TerrainSize;
UInt32					TerrainLayerSize;
struct Vector2f			TerrainMousePosition;
struct Color4ub			TerrainAmbientColor = { 255, 255, 255, 255 };

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Return a pointer to terrain
////////////////////////////////////////////////////////////
struct TerrainEntity * TerrainGet()
{
	return Terrain;
}

////////////////////////////////////////////////////////////
/// Get a entity from the terrain
////////////////////////////////////////////////////////////
struct TerrainEntity * TerrainGetEntity(UInt32 X, UInt32 Y)
{
	return (struct TerrainEntity*)&Terrain[X + Y * TerrainWidth];
}

////////////////////////////////////////////////////////////
/// Create a default terrain
////////////////////////////////////////////////////////////
bool TerrainCreate(UInt8 Layers, UInt32 Width, UInt32 Height)
{
	// Set the size
	TerrainWidth		= Width;
	TerrainHeight		= Height;
	TerrainSize			= Width * Height;
	TerrainLayerSize	= Layers;

	// Destroy if it is created
	TerrainDestroy();

	// Create it
	Terrain = (struct TerrainEntity*)(malloc(sizeof(struct TerrainEntity) * TerrainSize));

	if (Terrain)
	{
		UInt32 x, y;

		for (x = 0; x < Width; x++)
		{
			for (y = 0; y < Height; y++)
			{
				// Create the layers
				//TerrainGetTile(x, y)->Layers = (struct Grh*)(malloc(sizeof(struct Grh) * TerrainLayerSize));

				//if (TerrainGetTile(x, y)->Layers)
				//{
				//	UInt32 Layer;

				//	for (Layer = 0; Layer < Layers; Layer++)
				//	{
				//		IndexInitializeGrh(&TerrainGetTile(x, y)->Layers[Layer], 0, -1);
				//	}
				//}
				//else
				//	return false;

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

				// Set the default color
				//memcpy(&TerrainGetTile(x, y)->Color[0], &Color, sizeof(struct Color4ub));
				//memcpy(&TerrainGetTile(x, y)->Color[1], &Color, sizeof(struct Color4ub));
				//memcpy(&TerrainGetTile(x, y)->Color[2], &Color, sizeof(struct Color4ub));
				//memcpy(&TerrainGetTile(x, y)->Color[3], &Color, sizeof(struct Color4ub));

				// Erase NPCs
				//TerrainGetTile(x, y)->Character = NULL;

				// Erase Objects
				//TerrainGetTile(x, y)->Object->Index = 0x00;
			}
		}

		return true;
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Destroy the terrain
////////////////////////////////////////////////////////////
void TerrainDestroy()
{
	if (Terrain)
	{
		UInt32 x, y;

		// Delete all tile layers
		for (x = 0; x < TerrainWidth; x++)
		{
			for (y = 0; y < TerrainHeight; y++)
			{
				// Erase character
				//if (TerrainGetTile(x, y)->Character)
				//	CharacterErase(TerrainGetTile(x, y));

				// Delete the layers
				// Delete(TerrainGetTile(x, y)->Layers);
			}

		}

		// Free it
		Delete(Terrain);

		Terrain = NULL;
	}
}

////////////////////////////////////////////////////////////
/// Add a texture to the terrain (texture is the grh index)
////////////////////////////////////////////////////////////
void TerrainAddTexture(UInt32 Texture, UInt8 Layer, UInt32 X, UInt32 Y)
{
	if (Terrain)
	{
		//if (Layer < TerrainLayerSize && X < TerrainWidth && Y < TerrainHeight)
		//	IndexInitializeGrh(&TerrainGetTile(X, Y)->Layers[Layer], Texture, -1);
	}
}

////////////////////////////////////////////////////////////
/// Remove a texture to the terrain
////////////////////////////////////////////////////////////
void TerrainRemoveTexture(UInt8 Layer, UInt32 X, UInt32 Y)
{
	if (Terrain)
	{
		//if (Layer < TerrainLayerSize && X < TerrainWidth && Y < TerrainHeight)
		//	IndexInitializeGrh(&TerrainGetTile(X, Y)->Layers[Layer], 0, -1);
	}
}*/
