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

#ifndef	WORLD_TERRAIN_RENDER_H
#define WORLD_TERRAIN_RENDER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Graphics/Cache.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define TERRAIN_USE_NV_VAR_FENCE

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct TerrainRenderType
{
	integer						BaseTexture;			//< Base texture object
	integer						SplatTexture[3];		//< Splat texture objects
	uinteger					TextureSize;			//< Texture tile size in pixels
	uinteger					TextureTile;			//< Number of texture tiles per height map side
	uinteger					BaseTextureTile;		//< Number of base texture tiles per height map side

	uint16 *					PatchIndex;				//< Patch indexes (max PatchSize = 128)
	struct CacheType			PatchVertexCache;		//< Cache for patch vertex arrays
	uinteger					PatchVertexCacheSize;	//< Requested cache size
	struct CacheObjectType **	PatchVertexPtr;			//< Pointers to the patch vertex arrays
	float *						PatchErrorArray;		//< Patch error arrays
	uinteger					PatchErrorArraySize;	//< Size of patch error array
	struct CacheType			PatchIndexCache;		//< Cache for patch index arrays
	uinteger					PAtchIndexCacheSize;	//< Requested cache index size
	struct CacheObjectType **	PatchIndexPtr;			//< Pointers to the patch index arrays
};

////////////////////////////////////////////////////////////
// Terrain include
////////////////////////////////////////////////////////////
#include <World/Terrain.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

#endif // WORLD_TERRAIN_RENDER_H
