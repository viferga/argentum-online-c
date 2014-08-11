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
	//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	integer c, M, D, xinc=1, yinc=1;
	integer maxx, maxy, minx, miny;
	integer x0, x, y0, y, z0, z;
	integer X, Y;
	float dist, elevation;

	x = x0 = Point->x;
	y = y0 = Point->y;
	z = z0 = Point->z;

	maxx = x0 + Terrain->HeightMapTile * Terrain->HeightMapSize;
	maxy = y0 + Terrain->HeightMapTile * Terrain->HeightMapSize;
	minx = x0 - Terrain->HeightMapTile * Terrain->HeightMapSize;
	miny = y0 - Terrain->HeightMapTile * Terrain->HeightMapSize;

	*e = INT_MIN;

	if (dx < 0)
	{
		xinc = -1;
		dx = -dx;
	}

	if (dy < 0)
	{
		yinc = -1;
		dy = -dy;
	}

	if (dy < dx)
	{
		c = 2 * dx;
		D = M = 2 * dy;
		x += xinc;

		if (D > dx)
		{
			y += yinc;
			D -= c;
		}

		while (x <= maxx && x >= minx)
		{
			X = x & (Terrain->HeightMapSize - 1);
			Y = y & (Terrain->HeightMapSize - 1);
			z = Terrain->HeightMap[X + Y*(Terrain->HeightMapSize + 1)];
			dist = sqrt(SQR(x - x0) + SQR(y - y0));
			elevation = (z - z0) / dist;

			if (elevation > *e)
			{
				*d = dist;
				*e = elevation;
				Coordinates->x = x;
				Coordinates->y = y;
				Coordinates->z = z;
			}

			x += xinc;
			D += M;
			
			if (D > dx)
			{
				y += yinc;
				D -= c;
			}
		}
	}
	else
	{
		c = 2 * dy;
		D = M = 2 * dx;
		y += yinc;
		
		if (D > dy)
		{
			x += xinc;
			D -= c;
		}

		while (y <= maxy && y >= miny)
		{
			X = x & (Terrain->HeightMapSize - 1);
			Y = y & (Terrain->HeightMapSize - 1);
			z = Terrain->HeightMap[X + Y*(Terrain->HeightMapSize + 1)];
			dist = sqrt(SQR(x - x0) + SQR(y - y0));
			elevation = (z - z0) / dist;
			
			if (elevation > *e)
			{
				*d = dist;
				*e = elevation;
				Coordinates->x = x;
				Coordinates->y = y;
				Coordinates->z = z;
			}

			y += yinc;
			D += M;

			if (D > dy)
			{
				x += xinc;
				D -= c;
			}
		}
	}
}

void TerrainOcclusionFindSectorHorizon(struct TerrainOcclusionType * Occlusion, struct Vector3i * Point,
									   uinteger Sector, float * Distance, float * Elevation,
									   struct Vector2i * MinHorizonPoint)
{
	uinteger i;


	// <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	int dx, dy;
	float s, c, dist, elevation;
	int hp[3];

	// For each sub-sector
	for (i = 0; i < Occlusion->SubSectors; i++) {

		// Find the horizon point
		s = l->subSectorTrig[2*(Sector * l->subSectors + i) + 0];
		c = l->subSectorTrig[2*(Sector * l->subSectors + i) + 1];
		dx = (int)floor(c*l->hmSize + 0.5f);
		dy = (int)floor(s*l->hmSize + 0.5f);

		TerrainOcclusionFindHorizon(l, Point, dx, dy, &dist, &elevation, hp);

		// Save the minimum elevation horizon point at
		//   the greatest distance in the return variables
		if (!i)
		{
			*Elevation = elevation;
			*Distance = dist;
			hmin[0] = hp[0];
			hmin[1] = hp[1];
		}
		else
		{
			if (elevation < *Elevation)
			{
				*Elevation = elevation;
			}

			if (dist > *d)
			{
				*Distance = dist;
				hmin[0] = hp[0];
				hmin[1] = hp[1];
			}
		}
	}

	// Calculate z for the returned distance and elevation
	hmin[2] = (int)floor((*Distance) * (*Elevation) + Point->z);
}



void TerrainOcclusionCalcHorizonPoints(struct TerrainType * Terrain, struct Vector2i * Point, uinteger Sector)
{

	// <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	int X, Y, p[3], hmin[3], *hp;
	float distance, elevation;

	hp = l->horizonPoints;

	// For each point in the patch
	for (p[1] = p0[1]; p[1] <= (p0[1]+l->patchSize); p[1]++) {
		Y = p[1] & (l->hmSize - 1);

		for (p[0] = p0[0]; p[0] <= (p0[0]+l->patchSize); p[0]++) {
			X = p[0] & (l->hmSize - 1);

			p[2] = l->hm[X + Y*(l->hmSize + 1)];

			// Find the minimum elevation horizon point for the sector
			lscvis_findSectorHorizon(l, p, i, &distance, &elevation, hmin);

			// Save the projected heightmap point
			lscvis_perpProject(l, p, i, hp);
			hp += 2;

			// Save the projected minimum horizon point
			lscvis_perpProject(l, hmin, i, hp);
			hp += 2;
		}
	}
}
