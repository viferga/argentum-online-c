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
#include <World/EntityCollision.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Generic collision type definition
////////////////////////////////////////////////////////////
const struct ComponentCollisionType ComponentCollisionAttr = {
	TypeInit(Update, NULL),
	TypeInit(Collide, NULL),
	ExprInit(CollideImpl,
				ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_BOX, NULL),
				ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_SPHERE, NULL)
			)
};

const struct ComponentImplType ComponentCollisionImpl = {
	ExprInit(Base, TypeInit(Create, NULL), TypeInit(Destroy, NULL)),
	TypeInit(Type, COMPONENT_TYPE_COLLISION),
	UnionInit(Attributes, Collision, &ComponentCollisionAttr)
};

////////////////////////////////////////////////////////////
/// Bounding box collision type definition
////////////////////////////////////////////////////////////
const struct ComponentCollisionType ComponentCollisionBoxAttr = {
	TypeInit(Update, &EntityCollisionBoxUpdate),
	TypeInit(Collide, &EntityCollisionBoxCollide),
	TypeInit(CollideImpl,
			ExprInit(
				ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_BOX, &CollisionBoxCollideImplBox),
				ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_SPHERE, &CollisionBoxCollideImplSphere)
				)
			)
};

const struct ComponentImplType ComponentCollisionBoxImpl = {
	ExprInit(Base, TypeInit(Create, &EntityCollisionBoxCreate), TypeInit(Destroy, &EntityCollisionBoxDestroy)),
	TypeInit(Type, COMPONENT_TYPE_COLLISION),
	UnionInit(Attributes, Collision, &ComponentCollisionBoxAttr)
};

////////////////////////////////////////////////////////////
/// Bounding sphere collision type definition
////////////////////////////////////////////////////////////
const struct ComponentCollisionType ComponentCollisionSphereAttr = {
	TypeInit(Update, &EntityCollisionSphereUpdate),
	TypeInit(Collide, &EntityCollisionSphereCollide),
	TypeInit(CollideImpl,
		ExprInit(
			ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_BOX, &CollisionSphereCollideImplBox),
			ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_SPHERE, &CollisionSphereCollideImplSphere)
			)
		)
};

const struct ComponentImplType ComponentCollisionSphereImpl = {
	ExprInit(Base, TypeInit(Create, &EntityCollisionSphereCreate), TypeInit(Destroy, &EntityCollisionSphereDestroy)),
	TypeInit(Type, COMPONENT_TYPE_COLLISION),
	UnionInit(Attributes, Collision, &ComponentCollisionSphereAttr)
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create a bounding box component
////////////////////////////////////////////////////////////
struct EntityType * EntityCollisionBoxCreate(struct EntityType * Entity)
{
	
}

////////////////////////////////////////////////////////////
/// Destroy a bounding box component
////////////////////////////////////////////////////////////
void EntityCollisionBoxDestroy(struct EntityType * Entity)
{

}

////////////////////////////////////////////////////////////
/// Update a bounding box component
////////////////////////////////////////////////////////////
void EntityCollisionBoxUpdate(struct EntityType * Entity, float ElapsedTime)
{

}

////////////////////////////////////////////////////////////
/// Check collision of a bounding box component
////////////////////////////////////////////////////////////
bool EntityCollisionBoxCollide(struct EntityType * Entity, struct EntityType * Target)
{

}

////////////////////////////////////////////////////////////
/// Create a bounding sphere component
////////////////////////////////////////////////////////////
struct EntityType * EntityCollisionSphereCreate(struct EntityType * Entity)
{

}

////////////////////////////////////////////////////////////
/// Destroy a bounding sphere component
////////////////////////////////////////////////////////////
void EntityCollisionSphereDestroy(struct EntityType * Entity)
{

}

////////////////////////////////////////////////////////////
/// Update a bounding sphere component
////////////////////////////////////////////////////////////
void EntityCollisionSphereUpdate(struct EntityType * Entity, float ElapsedTime)
{

}

////////////////////////////////////////////////////////////
/// Check collision of a bounding sphere component
////////////////////////////////////////////////////////////
bool EntityCollisionSphereCollide(struct EntityType * Entity, struct EntityType * Target)
{
	struct ComponentType * Collision = EntityComponentCollision(Entity);
	struct ComponentCollisionType * CollisionType = ComponentTypeCollision(Collision);
	struct ComponentCollisionData * CollisionData = ComponentDataCollision(Collision);
	struct ComponentCollisionData * Collider = ComponentDataCollision(EntityComponentCollision(Target));

	// Check for type of target
	if (BitSetIsSet(Target->DataType, COMPONENT_DATA_COLLISION_BOX))
	{
		return CollisionType->CollideImpl[COMPONENT_TYPE_COLLISION_IMPL_BOX](CollisionData, Collider);
	}
	else if (BitSetIsSet(Target->DataType, COMPONENT_DATA_COLLISION_SPHERE))
	{
		return CollisionType->CollideImpl[COMPONENT_TYPE_COLLISION_IMPL_SPHERE](CollisionData, Collider);
	}

	return false;
}
