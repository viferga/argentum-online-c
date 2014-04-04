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
bool TerrainLoadFromFile(struct TerrainType * Terrain, char * Path)
{
	// todo
	/*
	FILE * File;
	struct ResourceHeader Header;
	uint32 PoolSize;

	// Open it
	if (!fopen(&File, Path, "rb"))
	{
		// MemorySet(Terrain->HeightMap, 0, Size * Size * sizeof(uint8) + Size * 2);
		Terrain->HeightMap = NULL;
		return false;
	}

	// Begin read the file
	fread(&Header, sizeof(struct ResourceHeader), 1, File);

	// Checksum of resource
	// ...

	// Read the size of map
	fread(&Terrain->SizeMap, sizeof(uint32), 1, File);

	// Read terrain patch count
	fread(&Terrain->PatchCount, sizeof(uint32), 1, File);

	// Read terrain frame variance
	fread(&Terrain->FrameVariance, sizeof(uint32), 1, File);

	// Read terrain desired triangles
	fread(&Terrain->TriangleDesired, sizeof(uint32), 1, File);

	// Read terrain triangle pool size
	fread(&PoolSize, sizeof(uint32), 1, File);

	// Create the terrain triangle pool
	TrianglePoolCreate(&Terrain->TrianglePool, PoolSize);

	// Allocate the heightmap
	// Add an extra row above and below the height map
	//		The extra top row contains a copy of the last row in the height map
	//		The extra bottom row contains a copy of the first row in the height map
	// This simplifies the wrapping of height values to a trivial case
	Terrain->HeightMap = (uint8*)Allocate(Terrain->SizeMap * Terrain->SizeMap * sizeof(uint8) + Terrain->SizeMap * 2);

	// Read the heightmap
	fread(Terrain->HeightMap + Terrain->SizeMap, sizeof(uint8), (Terrain->SizeMap * Terrain->SizeMap), File);

	// Read texture information
	// todo!
	// Terrain->Hypotenuse = NULL; -> dynamic
	// Terrain->ZoneCoord = NULL;

	// Close the file
	fclose(File);

	// Copy the last row of the height map into the extra first row
	MemoryCopy(Terrain->HeightMap, Terrain->HeightMap + (Terrain->SizeMap * Terrain->SizeMap), Terrain->SizeMap);

	// Copy the first row of the height map into the extra last row
	MemoryCopy(Terrain->HeightMap + (Terrain->SizeMap * Terrain->SizeMap) + Terrain->SizeMap,
		   Terrain->HeightMap + Terrain->SizeMap,
		   Terrain->SizeMap);

	*/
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
