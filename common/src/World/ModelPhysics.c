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
#include <World/Model.h>

////////////////////////////////////////////////////////////
// Method prototypes
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create a physics component of a model
////////////////////////////////////////////////////////////
struct EntityType * ModelPhysicsCreate(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Destroy a model physics component
////////////////////////////////////////////////////////////
void ModelPhysicsDestroy(struct EntityType * Entity);

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize physics components
////////////////////////////////////////////////////////////
bool ModelFactoryInitializePhysics()
{
	// Initialize physics components
	if (!EntityFactoryCreateComponents(ModelFactoryGet(),
		COMPONENT_DATA_PHYSICS, COMPONENT_DATA_LENGTH_DEFAULT))
	{
		// Error: Invalid physics allocation
		return false;
	}

	return true;
}

////////////////////////////////////////////////////////////
/// Destroy physics component pool of model factory
////////////////////////////////////////////////////////////
void ModelFactoryDestroyPhysics()
{
	// Destroy physics components
	EntityFactoryDestroyComponents(ModelFactoryGet(), COMPONENT_DATA_PHYSICS);
}

////////////////////////////////////////////////////////////
/// Return the model physics implementation
////////////////////////////////////////////////////////////
const struct ComponentImplType * ModelComponentPhysicsImpl()
{
	static const struct ComponentImplType ModelComponentPhysicsTypeImpl = {
		ExprInit(Base, TypeInit(Create, &ModelPhysicsCreate), TypeInit(Destroy, &ModelPhysicsDestroy)),
		TypeInit(Type, COMPONENT_TYPE_PHYSICS),
		UnionInit(Attributes, Physics, &EntityComponentPhysicsAttr)
	};

	return &ModelComponentPhysicsTypeImpl;
}

////////////////////////////////////////////////////////////
/// Create a physics component of a model
////////////////////////////////////////////////////////////
struct EntityType * ModelPhysicsCreate(struct EntityType * Entity)
{
	if (Entity)
	{
		// Create physics component data reference
		struct ComponentType * Physics = EntityComponentPhysics(Entity);
		struct ComponentPhysicsType * PhysicsType = ComponentTypePhysics(Physics);

		// Set defaut physics values
		PhysicsType->Mass(Entity, MODEL_PHYSICS_MASS_DEFAULT);

		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy a model physics component
////////////////////////////////////////////////////////////
void ModelPhysicsDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		// Get physics component
		struct ComponentType * Physics = EntityComponentPhysics(Entity);
		struct ComponentPhysicsData * PhysicsData = ComponentDataPhysics(Physics);

		// ..
	}
}
