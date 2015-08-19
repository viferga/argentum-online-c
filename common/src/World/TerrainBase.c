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
// Definitions
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Terrain implicit quadtree macros
////////////////////////////////////////////////////////////
#define TerrainQuadtreeBottomLeft(Node)             (((Node) << 2) + 1)
#define TerrainQuadtreeBottomRight(Node)            (((Node) << 2) + 2)
#define TerrainQuadtreeTopLeft(Node)                (((Node) << 2) + 3)
#define TerrainQuadtreeTopRight(Node)               (((Node) << 2) + 4)

#define TerrainQuadtreeGetClipFlags(Node)           ((Node) & 0xFF)
#define TerrainQuadtreeGetMinZ(Node)                (((Node) >> 8) & 0xFF)
#define TerrainQuadtreeGetMaxZ(Node)                (((Node) >> 16) & 0xFF)

#define TerrainQuadtreeSetClipFlags(Node, Flags)    (((Node) & 0xFFFFFF00) | (Flags))
#define TerrainQuadtreeSetMinZ(Node, MinZ)          (((Node) & 0xFFFF00FF) | (MinZ) << 8)
#define TerrainQuadtreeSetMaxZ(Node, MaxZ)          (((Node) & 0xFF00FFFF) | (MaxZ) << 16)

/*

// Return a pointer to the patch
#define lsc_getPatch(l,px,py)	\
	(&l->patches[px + py * l->patchTile * l->hmTile])

// Return a pointer to the index array for a patch
#define lsc_getPatchIdxPtr(l,n)	(l->patchIdxPtr + n)
unsigned short *lsc_getPatchIdxArr(lsc l, int n, int L, int nL);
unsigned short *lsc_getPatchIdxArrCollisionDetect(lsc l, int n);

// Return a pointer to the vertex array for a patch
#define lsc_getPatchVtxPtr(l,m)	(l->patchVtxPtr + m)
float *lsc_getPatchVtxArr(lsc l, int m,
						  int x0, int x1, int y0, int y1);
float *lsc_getPatchVtxArrCollisionDetect(lsc l, int m,
										 int x0, int x1, int y0, int y1);

// Return a pointer to the error array for a patch
#define lsc_getPatchErrArr(l,m)	\
	((float*)(((unsigned char*)l->patchErrArr) + m * l->patchErrArrSz))
*/

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Function pointers to base terrain methods
////////////////////////////////////////////////////////////
const struct ComponentTerrainBaseType ComponentTerrainBaseAttr = {

    // ...

	{ NULL }

};

const struct ComponentImplType ComponentTerrainBaseImpl = {
	ExprInit(Base, TypeInit(Create, &TerrainBaseCreate), TypeInit(Destroy, &TerrainBaseDestroy)),
	TypeInit(Type, COMPONENT_TYPE_BASE),
	UnionInit(Attributes, Derived, (void *)(&ComponentTerrainBaseAttr))
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize base components
////////////////////////////////////////////////////////////
bool TerrainFactoryInitializeBase()
{
	// Initialize base components
	if (!EntityFactoryCreateComponents(TerrainFactoryGet(),
		COMPONENT_DATA_BASE, sizeof(struct TerrainComponentBaseData)))
	{
		// Error: Invalid base allocation
		return false;
	}

	return true;
}

////////////////////////////////////////////////////////////
/// Destroy base component pool of terrain factory
////////////////////////////////////////////////////////////
void TerrainFactoryDestroyBase()
{
	// Destroy base components
	EntityFactoryDestroyComponents(TerrainFactoryGet(), COMPONENT_DATA_BASE);
}

////////////////////////////////////////////////////////////
/// Create a base component of a terrain
////////////////////////////////////////////////////////////
struct EntityType * TerrainBaseCreate(struct EntityType * Entity)
{
	if (Entity)
	{
		// Obtain base component data reference
		struct ComponentType * Base = EntityComponentBase(Entity);
		struct TerrainComponentBaseData * BaseData = ComponentDataBase(Base, struct TerrainComponentBaseData);

        // Set default scale of the terrain
        Vector3fCopy(&BaseData->Scale, &Vector3fIdentity);


        // ...


		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Initialize base terrain properties
////////////////////////////////////////////////////////////
struct EntityType * TerrainBaseInitialize(struct EntityType * Entity, struct Vector3f * Scale/*,  ... */)
{
	if (Entity)
	{
		// Obtain base component data reference
		struct ComponentType * Base = EntityComponentBase(Entity);
		struct TerrainComponentBaseData * BaseData = ComponentDataBase(Base, struct TerrainComponentBaseData);

        // Set scale of the terrain
        if (Scale)
        {
            Vector3fCopy(&BaseData->Scale, Scale);
        }
        else
        {
            Vector3fCopy(&BaseData->Scale, &Vector3fIdentity);
        }


        // ...


		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy a terrain base component
////////////////////////////////////////////////////////////
void TerrainBaseDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		// Obtain base component data reference
		struct ComponentType * Base = EntityComponentBase(Entity);
		struct TerrainComponentBaseData * BaseData = ComponentDataBase(Base, struct TerrainComponentBaseData);


        // ...


	}
}



/*

////////////////////////////////////////////////////////////
/// Calculate the geomipmap level for a patch
////////////////////////////////////////////////////////////
uinteger TerrainPatchLevel(struct TerrainType * Terrain);

////////////////////////////////////////////////////////////
/// Calculate quadtree nodes for a given patch size
////////////////////////////////////////////////////////////
uinteger TerrainPatchNodes(struct TerrainType * Terrain, uinteger Size);

////////////////////////////////////////////////////////////
/// Return number of vertex for a patch size at desired mip level
////////////////////////////////////////////////////////////
uinteger TerrainPatchVertexSize(uinteger PatchSize, uinteger Level);

////////////////////////////////////////////////////////////
/// Return number of triangles for a patch size at desired mip level
////////////////////////////////////////////////////////////
uinteger TerrainPatchTriangleSize(uinteger PatchSize, uinteger Level);

////////////////////////////////////////////////////////////
/// Return number of quadtree nodes for the heightmap
////////////////////////////////////////////////////////////
uinteger TerrainHeightMapNodesSize(struct TerrainType * Terrain);

////////////////////////////////////////////////////////////
/// Return number of quadtree nodes for the terrain
////////////////////////////////////////////////////////////
uinteger TerrainNodesSize(struct TerrainType * Terrain);

////////////////////////////////////////////////////////////
/// Create a terrain
////////////////////////////////////////////////////////////
struct TerrainType * TerrainCreate()
{
	struct TerrainType * Terrain = (struct TerrainType *)MemoryAllocate(SIZEOF_TERRAIN);

	// Initialize terrain
	if (Terrain)
    {
        uinteger HeightmapPatchCount = sqr(Terrain->PatchTile);
        uinteger TerrainNodeCount = TerrainNodesSize(Terrain);
        uinteger HeightmapNodesCount = TerrainHeightMapNodesSize(Terrain);
        uinteger TerrainPatchCount = sqr(Terrain->HeightMapTile * Terrain->PatchTile);
        uinteger PatchIndexCount = TerrainPatchVertexSize(Terrain->PatchSize, 0);
        uinteger Levels = Terrain->Levels;
		uinteger DataSize = 16;


        // ...


        return Terrain;
    }

    return NULL;
}


////////////////////////////////////////////////////////////
/// Calculate the geomipmap level for a patch
////////////////////////////////////////////////////////////
uinteger TerrainPatchLevel(struct TerrainType * Terrain)
{
    if (Terrain)
    {
        uinteger Level = 0;
        uinteger PatchSizeIt = Terrain->PatchSize;

        while (PatchSizeIt > 0)
        {
            // Iterate to the next patch level
            PatchSizeIt >>= 1;

            // Count the level
            ++Level;
        }

        return Level;
    }

    return TERRAIN_PATCH_LEVEL_INVALID;
}

////////////////////////////////////////////////////////////
/// Calculate quadtree nodes for a given patch size
////////////////////////////////////////////////////////////
uinteger TerrainPatchNodes(struct TerrainType * Terrain, uinteger Size)
{
    if (Terrain)
    {
        // At least one node in a quadtree
        uinteger Nodes = 1;
        uinteger NodesAtLevel = 1;
        uinteger PatchSizeIt = Terrain->PatchSize;

        while (Size > PatchSizeIt)
        {
            // Calculate nodes at current level
            NodesAtLevel <<= 2;

            // Increment them to the current counter
            Nodes += NodesAtLevel;

            // Iterate to the next patch level
            Size >>= 1;
        }

        return Nodes;
    }

    return TERRAIN_NODES_SIZE_INVALID;
}

////////////////////////////////////////////////////////////
/// Return number of vertex for a patch size at desired mip level
////////////////////////////////////////////////////////////
uinteger TerrainPatchVertexSize(uinteger PatchSize, uinteger Level)
{
    return sqr((PatchSize >> Level) + 1);
}

////////////////////////////////////////////////////////////
/// Return number of triangles for a patch size at desired mip level
////////////////////////////////////////////////////////////
uinteger TerrainPatchTriangleSize(uinteger PatchSize, uinteger Level)
{
    return sqr(PatchSize >> Level) * 2;
}

////////////////////////////////////////////////////////////
/// Return number of quadtree nodes for the heightmap
////////////////////////////////////////////////////////////
uinteger TerrainHeightMapNodesSize(struct TerrainType * Terrain)
{
    return TerrainPatchNodes(Terrain, Terrain->HeightMapSize);
}

////////////////////////////////////////////////////////////
/// Return number of quadtree nodes for the terrain
////////////////////////////////////////////////////////////
uinteger TerrainNodesSize(struct TerrainType * Terrain)
{
    return TerrainPatchNodes(Terrain, Terrain->HeightMapSize * Terrain->HeightMapTile);
}
*/
