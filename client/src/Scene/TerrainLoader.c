////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Scene/TerrainLoader.h>
#include <System/IOHelper.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Load the terrain from file
////////////////////////////////////////////////////////////
bool TerrainLoadFromFile(struct TerrainType * Terrain, char * Path, uint32 Size)
{
	FILE * File;

	// Add an extra row above and below the height map
	//		The extra top row contains a copy of the last row in the height map
	//		The extra bottom row contains a copy of the first row in the height map
	// This simplifies the wrapping of height values to a trivial case
	Terrain->HeightMap = (uint8*)Allocate(Size * Size * sizeof(uint8) + Size * 2);

	// Open it
	if (!fopen(&File, Path, "rb"))
	{
		memset(Terrain->HeightMap, 0, Size * Size * sizeof(uint8) + Size * 2);
		return false;
	}

	fread(Terrain->HeightMap + Size, 1, (Size * Size), File);

	// Close the file
	fclose(File);

	// Copy the last row of the height map into the extra first row
	memcpy(Terrain->HeightMap, Terrain->HeightMap + (Size * Size), Size);

	// Copy the first row of the height map into the extra last row
	memcpy(Terrain->HeightMap + (Size * Size) + Size, Terrain->HeightMap + Size, Size);

	return true;
}

////////////////////////////////////////////////////////////
/// Load the terrain from memory
////////////////////////////////////////////////////////////
bool TerrainLoadFromMemory(struct TerrainType * Terrain, uint8 * Data, uint32 Size)
{
	// Nothing yet
	return false;
}
