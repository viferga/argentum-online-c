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
/// Implementation for colliding functions
////////////////////////////////////////////////////////////
bool CollisionBoxCollideImplBox(struct ComponentCollisionData * Collider, struct ComponentCollisionData * Target);

bool CollisionBoxCollideImplSphere(struct ComponentCollisionData * Collider, struct ComponentCollisionData * Target);

bool CollisionBoxCollideImplFrustum(struct ComponentCollisionData * Collider, struct ComponentCollisionData * Target);

bool CollisionSphereCollideImplBox(struct ComponentCollisionData * Collider, struct ComponentCollisionData * Target);

bool CollisionSphereCollideImplSphere(struct ComponentCollisionData * Collider, struct ComponentCollisionData * Target);

bool CollisionSphereCollideImplFrustum(struct ComponentCollisionData * Collider, struct ComponentCollisionData * Target);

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
	TypeInit(Collide, &EntityCollisionCollide),
	TypeInit(CollideImpl,
			ExprInit(
				ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_BOX, &CollisionBoxCollideImplBox),
				ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_SPHERE, &CollisionBoxCollideImplSphere),
				ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_FRUSTUM, &CollisionBoxCollideImplFrustum)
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
	TypeInit(Collide, &EntityCollisionCollide),
	TypeInit(CollideImpl,
		ExprInit(
			ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_BOX, &CollisionSphereCollideImplBox),
			ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_SPHERE, &CollisionSphereCollideImplSphere),
			ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_FRUSTUM, &CollisionSphereCollideImplFrustum)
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
	struct ComponentType * Collision = EntityComponentCollision(Entity);
	struct ComponentCollisionBoxData * CollisionData = ComponentDataCollisionBox(Collision);

	CollisionData->Box = BoundingBoxCreate();

	return Entity;
}

////////////////////////////////////////////////////////////
/// Destroy a bounding box component
////////////////////////////////////////////////////////////
void EntityCollisionBoxDestroy(struct EntityType * Entity)
{
	struct ComponentType * Collision = EntityComponentCollision(Entity);
	struct ComponentCollisionBoxData * CollisionData = ComponentDataCollisionBox(Collision);

	BoundingBoxDestroy(CollisionData->Box);
}

////////////////////////////////////////////////////////////
/// Update a bounding box component
////////////////////////////////////////////////////////////
void EntityCollisionBoxUpdate(struct EntityType * Entity, float ElapsedTime)
{
	// todo:
	//		get physics component, update from velocity and new position
	//		the new center of the bounding box, and update all
}

////////////////////////////////////////////////////////////
/// Create a bounding sphere component
////////////////////////////////////////////////////////////
struct EntityType * EntityCollisionSphereCreate(struct EntityType * Entity)
{
	struct ComponentType * Collision = EntityComponentCollision(Entity);
	struct ComponentCollisionSphereData * CollisionData = ComponentDataCollisionSphere(Collision);
	
	CollisionData->Sphere = BoundingSphereCreate();

	return Entity;
}

////////////////////////////////////////////////////////////
/// Destroy a bounding sphere component
////////////////////////////////////////////////////////////
void EntityCollisionSphereDestroy(struct EntityType * Entity)
{
	struct ComponentType * Collision = EntityComponentCollision(Entity);
	struct ComponentCollisionSphereData * CollisionData = ComponentDataCollisionSphere(Collision);

	BoundingSphereDestroy(CollisionData->Sphere);
}

////////////////////////////////////////////////////////////
/// Update a bounding sphere component
////////////////////////////////////////////////////////////
void EntityCollisionSphereUpdate(struct EntityType * Entity, float ElapsedTime)
{
	// todo:
	//		get physics component, update from velocity and new position
	//		the new center of the bounding sphere, and update all
}

////////////////////////////////////////////////////////////
/// Check collision against collider of a bounding volume component
////////////////////////////////////////////////////////////
bool EntityCollisionComponentCollide(struct EntityType * Entity, struct ComponentCollisionData * Collider, uinteger DataType)
{
	struct ComponentType * Collision = EntityComponentCollision(Entity);
	struct ComponentCollisionType * CollisionType = ComponentTypeCollision(Collision);
	struct ComponentCollisionData * CollisionData = ComponentDataCollision(Collision);

	// Check for type of target
	if (DataType == COMPONENT_DATA_COLLISION_BOX)
	{
		return CollisionType->CollideImpl[COMPONENT_TYPE_COLLISION_IMPL_BOX](CollisionData, Collider);
	}
	else if (DataType == COMPONENT_DATA_COLLISION_SPHERE)
	{
		return CollisionType->CollideImpl[COMPONENT_TYPE_COLLISION_IMPL_SPHERE](CollisionData, Collider);
	}
	else if (DataType == COMPONENT_DATA_COLLISION_FRUSTUM)
	{
		return CollisionType->CollideImpl[COMPONENT_TYPE_COLLISION_IMPL_FRUSTUM](CollisionData, Collider);
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Check collision of a bounding volume component
////////////////////////////////////////////////////////////
bool EntityCollisionCollide(struct EntityType * Entity, struct EntityType * Target)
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
	else if (BitSetIsSet(Target->DataType, COMPONENT_DATA_COLLISION_FRUSTUM))
	{
		return CollisionType->CollideImpl[COMPONENT_TYPE_COLLISION_IMPL_FRUSTUM](CollisionData, Collider);
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Implementation of box to box collision between entities
////////////////////////////////////////////////////////////
bool CollisionBoxCollideImplBox(struct ComponentCollisionData * Collider, struct ComponentCollisionData * Target)
{
	struct ComponentCollisionBoxData * ColliderBox = (struct ComponentCollisionBoxData *)Collider;
	struct ComponentCollisionBoxData * TargetBox = (struct ComponentCollisionBoxData *)Target;

	uint32 Result = BoundingBoxCollision(ColliderBox->Box, TargetBox->Box);

	return (Result == BOUNDING_BOX_INSIDE || Result == BOUNDING_BOX_OVERLAP);
}

////////////////////////////////////////////////////////////
/// Implementation of box to sphere collision between entities
////////////////////////////////////////////////////////////
bool CollisionBoxCollideImplSphere(struct ComponentCollisionData * Collider, struct ComponentCollisionData * Target)
{
	struct ComponentCollisionBoxData * ColliderBox = (struct ComponentCollisionBoxData *)Collider;
	struct ComponentCollisionSphereData * TargetSphere = (struct ComponentCollisionSphereData *)Target;

	uint32 Result = BoundingBoxCollisionSphere(ColliderBox->Box, &TargetSphere->Sphere->Center, TargetSphere->Sphere->Radius);

	return (Result == BOUNDING_BOX_INSIDE || Result == BOUNDING_BOX_OVERLAP);
}

////////////////////////////////////////////////////////////
/// Implementation of box to frustum collision between entities
////////////////////////////////////////////////////////////
bool CollisionBoxCollideImplFrustum(struct ComponentCollisionData * Collider, struct ComponentCollisionData * Target)
{
	struct ComponentCollisionBoxData * ColliderBox = (struct ComponentCollisionBoxData *)Collider;
	struct ComponentCollisionFrustumData * TargetFrustum = (struct ComponentCollisionFrustumData *)Target;

	uint32 Result = FrustumCheckBoundingBox(TargetFrustum->Frustum, ColliderBox->Box,
		FRUSTUM_OVERLAP_RIGHT | FRUSTUM_OVERLAP_LEFT | FRUSTUM_OVERLAP_NEAR | FRUSTUM_OVERLAP_FAR);

	return (Result == FRUSTUM_INSIDE || Result == FRUSTUM_OVERLAP);
}


////////////////////////////////////////////////////////////
/// Implementation of sphere to box collision between entities
////////////////////////////////////////////////////////////
bool CollisionSphereCollideImplBox(struct ComponentCollisionData * Collider, struct ComponentCollisionData * Target)
{
	struct ComponentCollisionSphereData * ColliderSphere = (struct ComponentCollisionSphereData *)Collider;
	struct ComponentCollisionBoxData * TargetBox = (struct ComponentCollisionBoxData *)Target;

	uint32 Result = BoundingSphereCollisionBox(ColliderSphere->Sphere, TargetBox->Box);

	return (Result == BOUNDING_SPHERE_INSIDE || Result == BOUNDING_SPHERE_OVERLAP);
}

////////////////////////////////////////////////////////////
/// Implementation of sphere to sphere collision between entities
////////////////////////////////////////////////////////////
bool CollisionSphereCollideImplSphere(struct ComponentCollisionData * Collider, struct ComponentCollisionData * Target)
{
	struct ComponentCollisionSphereData * ColliderSphere = (struct ComponentCollisionSphereData *)Collider;
	struct ComponentCollisionSphereData * TargetSphere = (struct ComponentCollisionSphereData *)Target;

	uint32 Result = BoundingSphereCollision(ColliderSphere->Sphere, TargetSphere->Sphere);

	return (Result == BOUNDING_SPHERE_INSIDE || Result == BOUNDING_SPHERE_OVERLAP);
}

////////////////////////////////////////////////////////////
/// Implementation of sphere to frustum collision between entities
////////////////////////////////////////////////////////////
bool CollisionSphereCollideImplFrustum(struct ComponentCollisionData * Collider, struct ComponentCollisionData * Target)
{
	struct ComponentCollisionSphereData * ColliderSphere = (struct ComponentCollisionSphereData *)Collider;
	struct ComponentCollisionFrustumData * TargetFrustum = (struct ComponentCollisionFrustumData *)Target;

	return FrustumCheckSphere(TargetFrustum->Frustum, &ColliderSphere->Sphere->Center, ColliderSphere->Sphere->Radius);
}
