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
// Method prototypes
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create a collision component of a terrain
////////////////////////////////////////////////////////////
struct EntityType * TerrainCollisionCreate(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Initialize terrain collision properties
////////////////////////////////////////////////////////////
struct EntityType * TerrainCollisionInitialize(struct EntityType * Entity /*, ... */);

////////////////////////////////////////////////////////////
/// Destroy a terrain collision component
////////////////////////////////////////////////////////////
void TerrainCollisionDestroy(struct EntityType * Entity);

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
const struct TerrainComponentCollisionType TerrainComponentCollisionAttr = {

    // ...

	{ NULL }
	
};

const struct ComponentImplType TerrainComponentCollisionTypeImpl = {
	ExprInit(Base, TypeInit(Create, &TerrainCollisionCreate), TypeInit(Destroy, &TerrainCollisionDestroy)),
	TypeInit(Type, COMPONENT_TYPE_COLLISION),
	UnionInit(Attributes, Derived, (void *)(&TerrainComponentCollisionAttr))
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize collision components
////////////////////////////////////////////////////////////
bool TerrainFactoryInitializeCollision()
{
	// Initialize collision components
	if (!EntityFactoryCreateComponents(TerrainFactoryGet(),
		COMPONENT_DATA_COLLISION, sizeof(struct TerrainComponentCollisionData)))
	{
		// Error: Invalid collision allocation
		return false;
	}

	return true;
}

////////////////////////////////////////////////////////////
/// Destroy collision component pool of terrain factory
////////////////////////////////////////////////////////////
void TerrainFactoryDestroyCollision()
{
	// Destroy collision components
	EntityFactoryDestroyComponents(TerrainFactoryGet(), COMPONENT_DATA_COLLISION);
}

////////////////////////////////////////////////////////////
/// Return the terrain collision implementation
////////////////////////////////////////////////////////////
const struct ComponentImplType * TerrainComponentCollisionImpl()
{
	return &TerrainComponentCollisionTypeImpl;
}

////////////////////////////////////////////////////////////
/// Create a collision component of a terrain
////////////////////////////////////////////////////////////
struct EntityType * TerrainCollisionCreate(struct EntityType * Entity)
{
	if (Entity)
	{
		// Create transform component data reference
        struct ComponentType * Transform = EntityComponentTransform(Entity);
        struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

		// Create collision component data reference
        struct ComponentType * Collision = EntityComponentCollision(Entity);
		struct TerrainComponentCollisionData * CollisionData = ComponentDataDerived(Collision, struct TerrainComponentCollisionData);


        // ...


		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Initialize terrain collision properties
////////////////////////////////////////////////////////////
struct EntityType * TerrainCollisionInitialize(struct EntityType * Entity /*, ... */)
{
	if (Entity)
	{
		// Create transform component data reference
        struct ComponentType * Transform = EntityComponentTransform(Entity);
        struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

        // Create collision component data reference
        struct ComponentType * Collision = EntityComponentCollision(Entity);
		struct TerrainComponentCollisionData * CollisionData = ComponentDataDerived(Collision, struct TerrainComponentCollisionData);


		// ...


		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy a terrain collision component
////////////////////////////////////////////////////////////
void TerrainCollisionDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		// Get collision component
		struct ComponentType * Collision = EntityComponentCollision(Entity);

		// ..
	}
}
