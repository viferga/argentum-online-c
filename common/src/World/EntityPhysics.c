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
#include <World/Entity.h>
#include <World/EntityPhysics.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////

//< Generic collision type definition
struct ComponentPhysicsType ComponentPhysicsAttr = {
	TypeInit(Generate, &EntityPhysicsGenerate),
	TypeInit(Velocity, &EntityPhysicsVelocity)
};

struct ComponentImplType ComponentPhysicsImpl = {
	ExprInit(Base, TypeInit(Create, &EntityPhysicsCreate), TypeInit(Destroy, &EntityPhysicsDestroy)),
	TypeInit(Type, COMPONENT_TYPE_PHYSICS),
	UnionInit(Attributes, Physics, &ComponentPhysicsAttr)
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create a physics component
////////////////////////////////////////////////////////////
struct EntityType * EntityPhysicsCreate(struct EntityType * Entity)
{
	struct ComponentType * Physics = EntityComponentPhysics(Entity);
	struct ComponentPhysicsData * PhysicsData = ComponentDataPhysics(Physics);

	// Initialize physics data
	Vector3fSetNull(&PhysicsData->Velocity);

	Vector3fSetNull(&PhysicsData->Acceleration);

	Vector3fSetNull(&PhysicsData->Force);

	PhysicsData->Mass = 1.0f;

	return Entity;
}

////////////////////////////////////////////////////////////
/// Destroy a physics component
////////////////////////////////////////////////////////////
void EntityPhysicsDestroy(struct EntityType * Entity)
{

}

////////////////////////////////////////////////////////////
/// Generate physics of the entity
////////////////////////////////////////////////////////////
void EntityPhysicsGenerate(struct EntityType * Entity, float ElapsedTime)
{
	struct ComponentType * Physics = EntityComponentPhysics(Entity);
	struct ComponentPhysicsData * PhysicsData = ComponentDataPhysics(Physics);

	// ..
}

////////////////////////////////////////////////////////////
/// Set velocity of the entity
////////////////////////////////////////////////////////////
void EntityPhysicsVelocity(struct EntityType * Entity, struct Vector3f * Velocity)
{
	struct ComponentType * Physics = EntityComponentPhysics(Entity);
	struct ComponentPhysicsData * PhysicsData = ComponentDataPhysics(Physics);
	
	Vector3fCopy(&PhysicsData->Velocity, Velocity);
}
