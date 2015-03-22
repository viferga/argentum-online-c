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
#include <System/Memory/General.h>
#include <World/TerrainOcclusion.h>
#include <World/TerrainLoader.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

void TerrainOcclusionBuildTrigTables(struct TerrainOcclusionType * Occlusion)
{
	uinteger Count;

	// Sector table
	Count = Occlusion->Sectors;

	if (Occlusion->SectorTrigTable)
	{
		float Degrees;
		uinteger i;

		for (i = 0; i < Count; i++)
		{
			Degrees = 2 * MATH_PI * ((float)i + 0.5f) / (float)Count;

			Occlusion->SectorTrigTable[i * 2] = (float)sin(Degrees);
			Occlusion->SectorTrigTable[i * 2 + 1] = (float)cos(Degrees);
		}
	}

	// Subsector table
	Count = Occlusion->Sectors * Occlusion->SubSectors;

	Occlusion->SubSectorTrigTable = (float*)MemoryAllocate(2 * Count * sizeof(float));

	if (Occlusion->SubSectorTrigTable)
	{
		float Degrees;
		uinteger i;

		for (i = 0; i < Count; i++)
		{
			Degrees = 2 * MATH_PI * ((float)i + 0.5f) / (float)Count;

			Occlusion->SubSectorTrigTable[i * 2] = (float)sin(Degrees);
			Occlusion->SubSectorTrigTable[i * 2 + 1] = (float)cos(Degrees);
		}
	}
}

void TerrainOcclusionPerpProject(struct TerrainOcclusionType * Occlusion, struct Vector2i * Point, uinteger Sector, struct Vector2i * Result)
{
	Result->x = (integer)floor(Point->x * Occlusion->SectorTrigTable[2 * Sector + 1] +
						   Point->y * Occlusion->SectorTrigTable[2 * Sector] + 0.5f);
	Result->y = Point->y;
}

void TerrainOcclusionFindHorizon(struct TerrainType * Terrain, struct Vector3i * Point, struct Vector2i * Direction,
								 float * Distance, float * Elevation, struct Vector3i * Coordinates)
{
	struct Vector2i Increment, Max, Min;
	struct Vector3i Vector, Vector0;
	integer C, M, D;
	integer X, Y;
	float Dist, Elev;

	Vector2iSet(&Increment, 1, 1);

	Vector.x = Vector0.x = Point->x;
	Vector.y = Vector0.y = Point->y;
	Vector.z = Vector0.z = Point->z;

	Max.x = Vector0.x + Terrain->HeightMapTile * Terrain->HeightMapSize;
	Max.y = Vector0.y + Terrain->HeightMapTile * Terrain->HeightMapSize;
	Min.x = Vector0.x - Terrain->HeightMapTile * Terrain->HeightMapSize;
	Min.y = Vector0.y - Terrain->HeightMapTile * Terrain->HeightMapSize;

	*Elevation = INT_MIN;

	if (Direction->x < 0)
	{
		Increment.x = -1;
		Direction->x = -Direction->x;
	}

	if (Direction->y < 0)
	{
		Increment.y = -1;
		Direction->y = -Direction->y;
	}

	if (Direction->y < Direction->x)
	{
		C = 2 * Direction->x;
		D = M = 2 * Direction->y;
		Vector.x += Increment.x;

		if (D > Direction->x)
		{
			Vector.y += Increment.y;
			D -= C;
		}

		while (Vector.x <= Max.x && Vector.x >= Min.x)
		{
			X = Vector.x & (Terrain->HeightMapSize - 1);
			Y = Vector.y & (Terrain->HeightMapSize - 1);
			Vector.z = Terrain->HeightMap[X + Y*(Terrain->HeightMapSize + 1)];
			Dist = (float)sqrt(sqr(Vector.x - Vector0.x) + sqr(Vector.y - Vector0.y));
			Elev = (Vector.z - Vector0.z) / Dist;

			if (Elev > *Elevation)
			{
				*Distance = Dist;
				*Elevation = Elev;
				Coordinates->x = Vector.x;
				Coordinates->y = Vector.y;
				Coordinates->z = Vector.z;
			}

			Vector.x += Increment.x;
			D += M;
			
			if (D > Direction->x)
			{
				Vector.y += Increment.y;
				D -= C;
			}
		}
	}
	else
	{
		C = 2 * Direction->y;
		D = M = 2 * Direction->x;
		Vector.y += Increment.y;
		
		if (D > Direction->y)
		{
			Vector.x += Increment.x;
			D -= C;
		}

		while (Vector.y <= Max.y && Vector.y >= Min.y)
		{
			X = Vector.x & (Terrain->HeightMapSize - 1);
			Y = Vector.y & (Terrain->HeightMapSize - 1);
			Vector.z = Terrain->HeightMap[X + Y * (Terrain->HeightMapSize + 1)];
			Dist = (float)sqrt(sqr(Vector.x - Vector0.x) + sqr(Vector.y - Vector0.y));
			Elev = (Vector.z - Vector0.z) / Dist;
			
			if (Elev > *Elevation)
			{
				*Distance = Dist;
				*Elevation = Elev;
				Coordinates->x = Vector.x;
				Coordinates->y = Vector.y;
				Coordinates->z = Vector.z;
			}

			Vector.y += Increment.y;
			D += M;

			if (D > Direction->y)
			{
				Vector.x += Increment.x;
				D -= C;
			}
		}
	}
}

void TerrainOcclusionFindSectorHorizon(struct TerrainType * Terrain, struct Vector3i * Point,
									   uinteger Sector, float * Distance, float * Elevation,
									   struct Vector3i * MinHorizonPoint)
{
	struct TerrainOcclusionType * Occlusion = TerrainOcclusion(Terrain);
	uinteger i;
	struct Vector2i Direction;
	float S, C, Dist, Elev;
	struct Vector3i Coordinates;

	// For each sub-sector
	for (i = 0; i < Occlusion->SubSectors; i++)
	{

		// Find the horizon point
		S = Occlusion->SubSectorTrigTable[2 * (Sector * Occlusion->SubSectors + i) + 0];
		C = Occlusion->SubSectorTrigTable[2 * (Sector * Occlusion->SubSectors + i) + 1];

		Vector2iSet(&Direction, (int32)floor(C * Terrain->HeightMapSize + 0.5f),
								(int32)floor(S * Terrain->HeightMapSize + 0.5f));

		TerrainOcclusionFindHorizon(Terrain, Point, &Direction, &Dist, &Elev, &Coordinates);

		// Save the minimum elevation horizon point at the greatest distance in the return variables
		if (!i)
		{
			*Elevation = Elev;
			*Distance = Dist;
			MinHorizonPoint->x = Coordinates.x;
			MinHorizonPoint->y = Coordinates.y;
		}
		else
		{
			if (Elev < *Elevation)
			{
				*Elevation = Elev;
			}

			if (Dist > *Distance)
			{
				*Distance = Dist;
				MinHorizonPoint->x = Coordinates.x;
				MinHorizonPoint->y = Coordinates.y;
			}
		}
	}

	// Calculate z for the returned distance and elevation
	MinHorizonPoint->z = (int32)floor((*Distance) * (*Elevation) + Point->z);
}

void TerrainOcclusionCalcHorizonPoints(struct TerrainType * Terrain, struct Vector2i * Point, uinteger Sector)
{
	struct TerrainOcclusionType * Occlusion = TerrainOcclusion(Terrain);
	integer X, Y, * HorizonPoints;
	struct Vector3i TempPoint, HeightMin;
	float Distance, Elevation;

	HorizonPoints = Occlusion->HorizonPoints;

	// Foreach point in the patch
	for (TempPoint.y = Point->y; TempPoint.y <= (int32)(Point->y + Terrain->PatchSize); Point->y++)
	{
		Y = TempPoint.y & (Terrain->HeightMapSize - 1);

		for (TempPoint.x = Point->x; TempPoint.x <= (int32)(Point->x + Terrain->PatchSize); Point->x++)
		{
			X = TempPoint.x & (Terrain->HeightMapSize - 1);

			TempPoint.z = Terrain->HeightMap[X + Y * (Terrain->HeightMapSize + 1)];

			// Find the minimum elevation horizon point for the sector
			TerrainOcclusionFindSectorHorizon(Terrain, &TempPoint, Sector, &Distance, &Elevation, &HeightMin);

			// Save the projected heightmap point
			TerrainOcclusionPerpProject(Occlusion, &TempPoint, Sector, HorizonPoints);
			HorizonPoints += 2;

			// Save the projected minimum horizon point
			TerrainOcclusionPerpProject(Occlusion, &HeightMin, Sector, HorizonPoints);
			HorizonPoints += 2;
		}
	}
}
