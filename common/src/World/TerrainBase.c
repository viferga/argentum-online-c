/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//  A cross-platform mmorpg which keeps the original essence of
//  Argentum Online created by Pablo Ignacio Marquez (Gulfas Morgolock),
//  as combats, magics, guilds, although it has new implementations such as
//  3D graphics engine, new gameplay, and a better performance, among others.
//
//  Copyright (C) 2009-2015 Vicente Ferrer Garcia (Parra) - vic798@gmail.com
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
// Method prototypes
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create a base component of a terrain
////////////////////////////////////////////////////////////
struct EntityType * TerrainBaseCreate(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Initialize base terrain properties
////////////////////////////////////////////////////////////
struct EntityType * TerrainBaseInitialize(struct EntityType * Entity, struct Vector3f * Scale/*,  ... */);

////////////////////////////////////////////////////////////
/// Destroy a terrain base component
////////////////////////////////////////////////////////////
void TerrainBaseDestroy(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Calculate quadtree nodes for a given patch size
////////////////////////////////////////////////////////////
uinteger TerrainBasePatchNodes(struct TerrainComponentBaseData * TerrainBase, uinteger Size);

////////////////////////////////////////////////////////////
/// Return number of quadtree nodes for the heightmap
////////////////////////////////////////////////////////////
uinteger TerrainBaseHeightMapNodesSize(struct TerrainComponentBaseData * TerrainBase);

////////////////////////////////////////////////////////////
/// Return number of quadtree nodes for the terrain
////////////////////////////////////////////////////////////
uinteger TerrainBaseNodesSize(struct TerrainComponentBaseData * TerrainBase);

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
/// Return the terrain base implementation attributes
////////////////////////////////////////////////////////////
const void * TerrainComponentBaseAttr()
{
	static const struct TerrainComponentBaseType TerrainComponentBaseAttr = {
		TypeInit(Initialize, &TerrainBaseInitialize),
		TypeInit(PatchNodes, &TerrainBasePatchNodes),
		TypeInit(HeightMapNodesSize, &TerrainBaseHeightMapNodesSize),
		TypeInit(NodesSize, &TerrainBaseNodesSize)
	};

	return (const void *)&TerrainComponentBaseAttr;
}

////////////////////////////////////////////////////////////
/// Return the terrain base implementation
////////////////////////////////////////////////////////////
const struct ComponentImplType * TerrainComponentBaseImpl()
{
	static const struct ComponentImplType TerrainComponentBaseTypeImpl = {
		ExprInit(Base, TypeInit(Create, &TerrainBaseCreate), TypeInit(Destroy, &TerrainBaseDestroy)),
		TypeInit(Type, COMPONENT_TYPE_BASE),
		UnionInit(Attributes, Derived, &TerrainComponentBaseAttr)
	};

	return &TerrainComponentBaseTypeImpl;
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
		struct TerrainComponentBaseData * BaseData = ComponentDataDerived(Base, struct TerrainComponentBaseData);

		/*
		uinteger HeightmapPatchCount = sqr(BaseData->PatchTile);
		uinteger TerrainNodeCount = TerrainBaseNodesSize(BaseData);
		uinteger HeightmapNodesCount = TerrainBaseHeightMapNodesSize(BaseData);
		uinteger TerrainPatchCount = sqr(BaseData->HeightMapTile * BaseData->PatchTile);
		uinteger PatchIndexCount = TerrainPatchVertexSize(BaseData->PatchSize, 0);
		uinteger Levels = BaseData->Levels;
		*/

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
		struct TerrainComponentBaseData * BaseData = ComponentDataDerived(Base, struct TerrainComponentBaseData);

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
		struct TerrainComponentBaseData * BaseData = ComponentDataDerived(Base, struct TerrainComponentBaseData);


        // ...


	}
}

////////////////////////////////////////////////////////////
/// Calculate the geomipmap level for a patch
////////////////////////////////////////////////////////////
uinteger TerrainBasePatchLevel(struct TerrainComponentBaseData * TerrainBase)
{
	if (TerrainBase)
	{
		uinteger Level = 0;
		uinteger PatchSizeIt = TerrainBase->PatchSize;

		while (PatchSizeIt > 0)
		{
			// Iterate to the next patch level
			PatchSizeIt >>= 1;

			// Count the level
			++Level;
		}

		return Level;
	}

	return TERRAIN_BASE_PATCH_LEVEL_INVALID;
}

////////////////////////////////////////////////////////////
/// Calculate quadtree nodes for a given patch size
////////////////////////////////////////////////////////////
uinteger TerrainBasePatchNodes(struct TerrainComponentBaseData * TerrainBase, uinteger Size)
{
	if (TerrainBase)
	{
		// At least one node in a quadtree
		uinteger Nodes = 1;
		uinteger NodesAtLevel = 1;
		uinteger PatchSizeIt = TerrainBase->PatchSize;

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

	return TERRAIN_BASE_NODES_SIZE_INVALID;
}

////////////////////////////////////////////////////////////
/// Return number of quadtree nodes for the heightmap
////////////////////////////////////////////////////////////
uinteger TerrainBaseHeightMapNodesSize(struct TerrainComponentBaseData * TerrainBase)
{
	if (TerrainBase)
	{
		return TerrainBasePatchNodes(TerrainBase, TerrainBase->HeightMapSize);
	}

	return TERRAIN_BASE_NODES_SIZE_INVALID;
}

////////////////////////////////////////////////////////////
/// Return number of quadtree nodes for the terrain
////////////////////////////////////////////////////////////
uinteger TerrainBaseNodesSize(struct TerrainComponentBaseData * TerrainBase)
{
	if (TerrainBase)
	{
		return TerrainBasePatchNodes(TerrainBase, TerrainBase->HeightMapSize * TerrainBase->HeightMapTile);
	}

	return TERRAIN_BASE_NODES_SIZE_INVALID;
}
