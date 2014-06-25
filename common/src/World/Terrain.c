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
#include <World/Terrain.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct TerrainType
{
	uinteger					HeightMapSize;			//< Height map size (2^n)
	uinteger					PatchSize;				//< Patch size (2^p)
	uinteger					HeightMapTile;			//< Tiles in xy height map
	uinteger					PatchTile;				//< Patches per heightmap side
	uinteger					Levels;					//< Number of levels in a patch
	struct Vector3f				Scale;					//< Scale vector
	float						ErrorMetric;			//< Patch screen error
	uint8 *						HeightMap;				//< Height map data
	uint8 *						Data;					//< Data memory chunk
	struct TerrainPatchType		Patches;				//< Patches of terrain
	integer *					Quadtree;				//< Implicit quadtree
};

