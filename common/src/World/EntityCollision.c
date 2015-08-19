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
	ExprInit(Impl,
		ExprInit(Collide,
				ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_BOX, NULL),
				ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_SPHERE, NULL),
				ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_FRUSTUM, NULL)
			)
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
	TypeInit(Collide, &ComponentCollideBoxImpl),
	ExprInit(Impl,
		ExprInit(Collide,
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
	TypeInit(Collide, &ComponentCollideSphereImpl),
	ExprInit(Impl,
		ExprInit(Collide,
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
/// Bounding frustum collision type definition
////////////////////////////////////////////////////////////
const struct ComponentCollisionType ComponentCollisionFrustumAttr = {
	TypeInit(Update, &EntityCollisionFrustumUpdate),
	TypeInit(Collide, &ComponentCollideFrustumImpl),
	ExprInit(Impl,
		ExprInit(Collide,
			ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_BOX, &CollisionFrustumCollideImplBox),
			ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_SPHERE, &CollisionFrustumCollideImplSphere),
			ArrayInit(COMPONENT_TYPE_COLLISION_IMPL_FRUSTUM, NULL) // todo
		)
	)
};

const struct ComponentImplType ComponentCollisionFrustumImpl = {
	ExprInit(Base, TypeInit(Create, &EntityCollisionFrustumCreate), TypeInit(Destroy, &EntityCollisionFrustumDestroy)),
	TypeInit(Type, COMPONENT_TYPE_COLLISION),
	UnionInit(Attributes, Collision, &ComponentCollisionFrustumAttr)
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Check if entity collides with a collision data impl
////////////////////////////////////////////////////////////
bool EntityCollisionComponentCollide(struct EntityType * Entity, struct ComponentCollisionData * Collider, uint32 DataType)
{
    if (Entity && Collider)
    {
        struct ComponentType * Component = NULL;

        if (EntityComponentDataType(Entity, COMPONENT_DATA_COLLISION))
        {
            Component = EntityComponentCollision(Entity);
        }
        else if (EntityComponentDataType(Entity, COMPONENT_DATA_COLLISION_BOX))
        {
            Component = EntityComponentCollisionBox(Entity);
        }
        else if (EntityComponentDataType(Entity, COMPONENT_DATA_COLLISION_SPHERE))
        {
            Component = EntityComponentCollisionSphere(Entity);
        }

        else if (EntityComponentDataType(Entity, COMPONENT_DATA_COLLISION_FRUSTUM))
        {
            Component = EntityComponentCollisionFrustum(Entity);
        }

        if (Component)
        {
            struct ComponentCollisionType * EntityComponentType = ComponentTypeCollision(Component);

			return EntityComponentType->Impl.Collide[ComponentCollisionTypeGetImpl(DataType)](Component, Collider);
        }
    }

	return false;
}

////////////////////////////////////////////////////////////
/// Create a bounding box component
////////////////////////////////////////////////////////////
struct EntityType * EntityCollisionBoxCreate(struct EntityType * Entity)
{
	struct ComponentType * Collision = EntityComponentCollisionBox(Entity);
	struct ComponentCollisionBoxData * CollisionData = ComponentDataCollisionBox(Collision);

	// CollisionData->Box = BoundingBoxCreate();

	BoundingBoxInitialize(&CollisionData->Box);

	return Entity;
}

////////////////////////////////////////////////////////////
/// Destroy a bounding box component
////////////////////////////////////////////////////////////
void EntityCollisionBoxDestroy(struct EntityType * Entity)
{
	struct ComponentType * Collision = EntityComponentCollisionBox(Entity);
	struct ComponentCollisionBoxData * CollisionData = ComponentDataCollisionBox(Collision);

	// BoundingBoxDestroy(CollisionData->Box);
}

////////////////////////////////////////////////////////////
/// Update a bounding box component
////////////////////////////////////////////////////////////
void EntityCollisionBoxUpdate(struct EntityType * Entity, float ElapsedTime)
{
	struct ComponentType * Collision = EntityComponentCollisionBox(Entity);
	struct ComponentCollisionBoxData * CollisionData = ComponentDataCollisionBox(Collision);

	struct ComponentType * Transform = EntityComponentTransform(Entity);
	struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

	// todo:
	//		get physics component, update from velocity and new position
	//		the new center of the bounding box, and update all

	BoundingBoxMove(&CollisionData->Box, &TransformData->Position);
}

////////////////////////////////////////////////////////////
/// Check collision of a bounding box component
////////////////////////////////////////////////////////////
bool ComponentCollideBoxImpl(struct ComponentType * Collider, struct ComponentType * Target)
{
	struct ComponentCollisionType * TargetType = ComponentTypeCollision(Target);

	return TargetType->Impl.Collide[ComponentCollisionTypeGetImpl(Collider->DataImpl.Type)](Target, (struct ComponentCollisionData *)ComponentDataCollisionBox(Collider));
}

////////////////////////////////////////////////////////////
/// Implementation of box to box collision between entities
////////////////////////////////////////////////////////////
bool CollisionBoxCollideImplBox(struct ComponentType * Collider, struct ComponentCollisionData * Target)
{
	struct ComponentCollisionBoxData * ColliderBox = ComponentDataCollisionBox(Collider);
	struct ComponentCollisionBoxData * TargetBox = (struct ComponentCollisionBoxData *)Target;

	uint32 Result = BoundingBoxCollision(&ColliderBox->Box, &TargetBox->Box);

	return (Result == BOUNDING_BOX_INSIDE || Result == BOUNDING_BOX_OVERLAP);
}

////////////////////////////////////////////////////////////
/// Implementation of box to sphere collision between entities
////////////////////////////////////////////////////////////
bool CollisionBoxCollideImplSphere(struct ComponentType * Collider, struct ComponentCollisionData * Target)
{
	struct ComponentCollisionBoxData * ColliderBox = ComponentDataCollisionBox(Collider);
	struct ComponentCollisionSphereData * TargetSphere = (struct ComponentCollisionSphereData *)Target;

	uint32 Result = BoundingBoxCollisionSphere(&ColliderBox->Box, &TargetSphere->Sphere.Center, TargetSphere->Sphere.Radius);

	return (Result == BOUNDING_BOX_INSIDE || Result == BOUNDING_BOX_OVERLAP);
}

////////////////////////////////////////////////////////////
/// Implementation of box to frustum collision between entities
////////////////////////////////////////////////////////////
bool CollisionBoxCollideImplFrustum(struct ComponentType * Collider, struct ComponentCollisionData * Target)
{
	struct ComponentCollisionBoxData * ColliderBox = ComponentDataCollisionBox(Collider);
	struct ComponentCollisionFrustumData * TargetFrustum = (struct ComponentCollisionFrustumData *)Target;

	uint32 Result = FrustumCheckBoundingBox(&TargetFrustum->Frustum, &ColliderBox->Box,
		FRUSTUM_OVERLAP_TOP | FRUSTUM_OVERLAP_BOTTOM | FRUSTUM_OVERLAP_RIGHT |
		FRUSTUM_OVERLAP_LEFT | FRUSTUM_OVERLAP_NEAR | FRUSTUM_OVERLAP_FAR);

	return (Result & FRUSTUM_INSIDE || Result & FRUSTUM_OVERLAP);
}

////////////////////////////////////////////////////////////
/// Create a bounding sphere component
////////////////////////////////////////////////////////////
struct EntityType * EntityCollisionSphereCreate(struct EntityType * Entity)
{
	struct ComponentType * Collision = EntityComponentCollisionSphere(Entity);
	struct ComponentCollisionSphereData * CollisionData = ComponentDataCollisionSphere(Collision);

	// CollisionData->Sphere = BoundingSphereCreate();

	BoundingSphereInitialize(&CollisionData->Sphere);

	return Entity;
}

////////////////////////////////////////////////////////////
/// Destroy a bounding sphere component
////////////////////////////////////////////////////////////
void EntityCollisionSphereDestroy(struct EntityType * Entity)
{
	struct ComponentType * Collision = EntityComponentCollisionSphere(Entity);
	struct ComponentCollisionSphereData * CollisionData = ComponentDataCollisionSphere(Collision);

	// BoundingSphereDestroy(CollisionData->Sphere);
}

////////////////////////////////////////////////////////////
/// Update a bounding sphere component
////////////////////////////////////////////////////////////
void EntityCollisionSphereUpdate(struct EntityType * Entity, float ElapsedTime)
{
	struct ComponentType * Collision = EntityComponentCollisionSphere(Entity);
	struct ComponentCollisionSphereData * CollisionData = ComponentDataCollisionSphere(Collision);

	struct ComponentType * Transform = EntityComponentTransform(Entity);
	struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

	// todo:
	//		get physics component, update from velocity and new position
	//		the new center of the bounding sphere, and update all

	BoundingSphereMove(&CollisionData->Sphere, &TransformData->Position);
}

////////////////////////////////////////////////////////////
/// Check collision of a bounding sphere component
////////////////////////////////////////////////////////////
bool ComponentCollideSphereImpl(struct ComponentType * Collider, struct ComponentType * Target)
{
	struct ComponentCollisionType * TargetType = ComponentTypeCollision(Target);

	return TargetType->Impl.Collide[ComponentCollisionTypeGetImpl(Collider->DataImpl.Type)](Target, (struct ComponentCollisionData *)ComponentDataCollisionSphere(Collider));
}

////////////////////////////////////////////////////////////
/// Implementation of sphere to box collision between entities
////////////////////////////////////////////////////////////
bool CollisionSphereCollideImplBox(struct ComponentType * Collider, struct ComponentCollisionData * Target)
{
	struct ComponentCollisionSphereData * ColliderSphere = ComponentDataCollisionSphere(Collider);
	struct ComponentCollisionBoxData * TargetBox = (struct ComponentCollisionBoxData *)Target;

	uint32 Result = BoundingSphereCollisionBox(&ColliderSphere->Sphere, &TargetBox->Box);

	return (Result == BOUNDING_SPHERE_INSIDE || Result == BOUNDING_SPHERE_OVERLAP);
}

////////////////////////////////////////////////////////////
/// Implementation of sphere to sphere collision between entities
////////////////////////////////////////////////////////////
bool CollisionSphereCollideImplSphere(struct ComponentType * Collider, struct ComponentCollisionData * Target)
{
	struct ComponentCollisionSphereData * ColliderSphere = ComponentDataCollisionSphere(Collider);
	struct ComponentCollisionSphereData * TargetSphere = (struct ComponentCollisionSphereData *)Target;

	uint32 Result = BoundingSphereCollision(&ColliderSphere->Sphere, &TargetSphere->Sphere);

	return (Result == BOUNDING_SPHERE_INSIDE || Result == BOUNDING_SPHERE_OVERLAP);
}

////////////////////////////////////////////////////////////
/// Implementation of sphere to frustum collision between entities
////////////////////////////////////////////////////////////
bool CollisionSphereCollideImplFrustum(struct ComponentType * Collider, struct ComponentCollisionData * Target)
{
	struct ComponentCollisionSphereData * ColliderSphere = ComponentDataCollisionSphere(Collider);
	struct ComponentCollisionFrustumData * TargetFrustum = (struct ComponentCollisionFrustumData *)Target;

	return FrustumCheckSphere(&TargetFrustum->Frustum, &ColliderSphere->Sphere.Center, ColliderSphere->Sphere.Radius);
}

////////////////////////////////////////////////////////////
/// Create a frustum component
////////////////////////////////////////////////////////////
struct EntityType * EntityCollisionFrustumCreate(struct EntityType * Entity)
{
	struct ComponentType * Collision = EntityComponentCollisionFrustum(Entity);
	struct ComponentCollisionFrustumData * CollisionData = ComponentDataCollisionFrustum(Collision);

	// CollisionData->Frustum = FrustumCreate();

	FrustumInitialize(&CollisionData->Frustum);

	return Entity;
}

////////////////////////////////////////////////////////////
/// Destroy a frustum component
////////////////////////////////////////////////////////////
void EntityCollisionFrustumDestroy(struct EntityType * Entity)
{
	struct ComponentType * Collision = EntityComponentCollisionFrustum(Entity);
	struct ComponentCollisionFrustumData * CollisionData = ComponentDataCollisionFrustum(Collision);

	// FrustumDestroy(CollisionData->Frustum);
}

////////////////////////////////////////////////////////////
/// Update a frustum component
////////////////////////////////////////////////////////////
void EntityCollisionFrustumUpdate(struct EntityType * Entity, float ElapsedTime)
{
	struct ComponentType * Collision = EntityComponentCollisionFrustum(Entity);
	struct ComponentCollisionFrustumData * CollisionData = ComponentDataCollisionFrustum(Collision);


	// todo:
	//		update properly from the camera, what if to hold a pointer to the camera from the frustum?
}

////////////////////////////////////////////////////////////
/// Check collision of a view frustum volume component
////////////////////////////////////////////////////////////
bool ComponentCollideFrustumImpl(struct ComponentType * Collider, struct ComponentType * Target)
{
	struct ComponentCollisionType * TargetType = ComponentTypeCollision(Target);

	return TargetType->Impl.Collide[ComponentCollisionTypeGetImpl(Collider->DataImpl.Type)](Target, (struct ComponentCollisionData *)ComponentDataCollisionFrustum(Collider));
}

////////////////////////////////////////////////////////////
/// Implementation of frustum to box collision between entities
////////////////////////////////////////////////////////////
bool CollisionFrustumCollideImplBox(struct ComponentType * Collider, struct ComponentCollisionData * Target)
{
	struct ComponentCollisionFrustumData * ColliderFrustum = ComponentDataCollisionFrustum(Collider);
	struct ComponentCollisionBoxData * TargetBox = (struct ComponentCollisionBoxData *)Target;

	uint32 Result = FrustumCheckBoundingBox(&ColliderFrustum->Frustum, &TargetBox->Box,
		FRUSTUM_OVERLAP_TOP | FRUSTUM_OVERLAP_BOTTOM | FRUSTUM_OVERLAP_RIGHT |
		FRUSTUM_OVERLAP_LEFT | FRUSTUM_OVERLAP_NEAR | FRUSTUM_OVERLAP_FAR);

	return (Result & FRUSTUM_INSIDE || Result & FRUSTUM_OVERLAP);
}

////////////////////////////////////////////////////////////
/// Implementation of frustum to sphere collision between entities
////////////////////////////////////////////////////////////
bool CollisionFrustumCollideImplSphere(struct ComponentType * Collider, struct ComponentCollisionData * Target)
{
	struct ComponentCollisionFrustumData * ColliderFrustum = ComponentDataCollisionFrustum(Collider);
	struct ComponentCollisionSphereData * TargetSphere = (struct ComponentCollisionSphereData *)Target;

	return FrustumCheckSphere(&ColliderFrustum->Frustum, &TargetSphere->Sphere.Center, TargetSphere->Sphere.Radius);
}
