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
#include <World/Point.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
const struct ComponentImplType ComponentPointCollisionSphereImpl = {
	ExprInit(Base, TypeInit(Create, &PointCollisionSphereCreate), TypeInit(Destroy, &PointCollisionSphereDestroy)),
	TypeInit(Type, COMPONENT_TYPE_COLLISION),
	UnionInit(Attributes, Collision, &ComponentCollisionSphereAttr)
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize collision components
////////////////////////////////////////////////////////////
bool PointFactoryInitializeCollision()
{
	// Initialize collision components
	if (!EntityFactoryCreateComponents(PointFactoryGet(),
		COMPONENT_DATA_COLLISION_SPHERE, COMPONENT_DATA_LENGTH_DEFAULT))
	{
		// Error: Invalid collision allocation
		return false;
	}

	return true;
}

////////////////////////////////////////////////////////////
/// Destroy collision component pool of point factory
////////////////////////////////////////////////////////////
void PointFactoryDestroyCollision()
{
	// Destroy collision components
	EntityFactoryDestroyComponents(PointFactoryGet(), COMPONENT_DATA_COLLISION_SPHERE);
}

////////////////////////////////////////////////////////////
/// Create a collision shapere component of a point
////////////////////////////////////////////////////////////
struct EntityType * PointCollisionSphereCreate(struct EntityType * Entity)
{
	if (Entity)
	{
		// Create transform component data reference
        struct ComponentType * Transform = EntityComponentTransform(Entity);
        struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

		// Create collision component data reference
        struct ComponentType * Collision = EntityComponentCollisionSphere(Entity);
        struct ComponentCollisionSphereData * CollisionData = ComponentDataCollisionSphere(Collision);

		// Set default bounding sphere size
		CollisionData->Sphere.Radius = POINT_COLLISION_RADIUS_DEFAULT;

		// Set default bounding sphere position
		BoundingSphereMove(&CollisionData->Sphere, &TransformData->Position);

		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Initialize point collision properties
////////////////////////////////////////////////////////////
struct EntityType * PointCollisionInitialize(struct EntityType * Entity, float Radius)
{
	if (Entity)
	{
		// Create transform component data reference
        struct ComponentType * Transform = EntityComponentTransform(Entity);
        struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

        // Create collision component data reference
        struct ComponentType * Collision = EntityComponentCollisionSphere(Entity);
        struct ComponentCollisionSphereData * CollisionData = ComponentDataCollisionSphere(Collision);

		if (Radius <= 0.0f)
		{
			// Set default bounding sphere size by default
			CollisionData->Sphere.Radius = POINT_COLLISION_RADIUS_DEFAULT;
		}
		else
		{
			// Set default bounding sphere size
			CollisionData->Sphere.Radius = Radius;
		}

		// Set default bounding sphere position
		BoundingSphereMove(&CollisionData->Sphere, &TransformData->Position);

		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy a point collision sphere component
////////////////////////////////////////////////////////////
void PointCollisionSphereDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		// Get collision component
		struct ComponentType * Collision = EntityComponentCollisionSphere(Entity);

		// ..
	}
}
