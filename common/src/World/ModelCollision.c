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
#include <World/Model.h>

////////////////////////////////////////////////////////////
// Member prototypes
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create a collision shapere component of a model
////////////////////////////////////////////////////////////
struct EntityType * ModelCollisionCreate(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Destroy a model collision sphere component
////////////////////////////////////////////////////////////
void ModelCollisionDestroy(struct EntityType * Entity);

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize collision components
////////////////////////////////////////////////////////////
bool ModelFactoryInitializeCollision()
{
	// Initialize collision components
	if (!EntityFactoryCreateComponents(ModelFactoryGet(),
		COMPONENT_DATA_COLLISION_SPHERE, COMPONENT_DATA_LENGTH_DEFAULT))
	{
		// Error: Invalid collision allocation
		return false;
	}

	return true;
}

////////////////////////////////////////////////////////////
/// Destroy collision component pool of model factory
////////////////////////////////////////////////////////////
void ModelFactoryDestroyCollision()
{
	// Destroy collision components
	EntityFactoryDestroyComponents(ModelFactoryGet(), COMPONENT_DATA_COLLISION_SPHERE);
}

////////////////////////////////////////////////////////////
/// Return the model collision implementation
////////////////////////////////////////////////////////////
const struct ComponentImplType * ModelComponentCollisionImpl()
{
	static const struct ComponentImplType ModelComponentCollisionSphereTypeImpl = {
		ExprInit(Base, TypeInit(Create, &ModelCollisionCreate), TypeInit(Destroy, &ModelCollisionDestroy)),
		TypeInit(Type, COMPONENT_TYPE_COLLISION),
		UnionInit(Attributes, Collision, &EntityComponentCollisionSphereAttr)
	};

	return &ModelComponentCollisionSphereTypeImpl;
}

////////////////////////////////////////////////////////////
/// Create a collision sphere component of a model
////////////////////////////////////////////////////////////
struct EntityType * ModelCollisionCreate(struct EntityType * Entity)
{
	if (Entity)
	{
		// Create transform component data reference
		struct ComponentType * Transform = EntityComponentTransform(Entity);
		struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

		// Create collision component data reference
		struct ComponentType * Collision = EntityComponentCollisionSphere(Entity);
		struct ComponentCollisionSphereType * CollisionType = ComponentTypeCollisionSphere(Collision);

		// Set default bounding sphere size and position
		CollisionType->SetBounds(Entity, &TransformData->Position, MODEL_COLLISION_RADIUS_DEFAULT);

		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy a model collision sphere component
////////////////////////////////////////////////////////////
void ModelCollisionDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		// Create collision component data reference
		struct ComponentType * Collision = EntityComponentCollisionSphere(Entity);
		struct ComponentCollisionSphereData * CollisionData = ComponentDataCollisionSphere(Collision);

		// ..
	}
}
