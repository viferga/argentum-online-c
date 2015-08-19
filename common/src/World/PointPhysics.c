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
const struct ComponentImplType ComponentPointPhysicsImpl = {
	ExprInit(Base, TypeInit(Create, &PointPhysicsCreate), TypeInit(Destroy, &PointPhysicsDestroy)),
	TypeInit(Type, COMPONENT_TYPE_PHYSICS),
	UnionInit(Attributes, Physics, &ComponentPhysicsAttr)
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize physics components
////////////////////////////////////////////////////////////
bool PointFactoryInitializePhysics()
{
	// Initialize physics components
	if (!EntityFactoryCreateComponents(PointFactoryGet(),
		COMPONENT_DATA_PHYSICS, COMPONENT_DATA_LENGTH_DEFAULT))
	{
		// Error: Invalid physics allocation
		return false;
	}

	return true;
}

////////////////////////////////////////////////////////////
/// Destroy physics component pool of point factory
////////////////////////////////////////////////////////////
void PointFactoryDestroyPhysics()
{
	// Destroy physics components
	EntityFactoryDestroyComponents(PointFactoryGet(), COMPONENT_DATA_PHYSICS);
}

////////////////////////////////////////////////////////////
/// Create a physics component of a point
////////////////////////////////////////////////////////////
struct EntityType * PointPhysicsCreate(struct EntityType * Entity)
{
	if (Entity)
	{
		// Create physics component data reference
		struct ComponentType * Physics = EntityComponentPhysics(Entity);
		struct ComponentPhysicsData * PhysicsData = ComponentDataPhysics(Physics);

		// Set defaut physics values
		PhysicsData->Mass = POINT_PHYSICS_MASS_DEFAULT;

		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Initialize point physics properties
////////////////////////////////////////////////////////////
struct EntityType * PointPhysicsInitialize(struct EntityType * Entity, float Mass)
{
	if (Entity)
	{
		// Create physics component data reference
		struct ComponentType * Physics = EntityComponentPhysics(Entity);
		struct ComponentPhysicsData * PhysicsData = ComponentDataPhysics(Physics);

		if (Mass <= 0.0f)
		{
			// Set defaut physics values
			PhysicsData->Mass = POINT_PHYSICS_MASS_DEFAULT;
		}
		else
		{
			// Set physics values
			PhysicsData->Mass = Mass;
		}

		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy a point physics component
////////////////////////////////////////////////////////////
void PointPhysicsDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		// Get physics component
		struct ComponentType * Physics = EntityComponentPhysics(Entity);
		struct ComponentPhysicsData * PhysicsData = ComponentDataPhysics(Physics);

		// ..
	}
}
