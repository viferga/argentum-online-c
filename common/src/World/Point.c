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
#include <System/Memory/General.h>
#include <System/IOHelper.h>

#include <World/Point.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
const struct ComponentImplType ComponentPointBaseImpl = {
	ExprInit(Base, TypeInit(Create, &PointBaseCreate), TypeInit(Destroy, &PointBaseDestroy)),
	TypeInit(Type, COMPONENT_TYPE_BASE),
	UnionInit(Attributes, Base, &(ComponentPointBaseImpl.Base))
};

const struct ComponentImplType ComponentPointTransformImpl = {
	ExprInit(Base, TypeInit(Create, &PointTransformCreate), TypeInit(Destroy, &PointTransformDestroy)),
	TypeInit(Type, COMPONENT_TYPE_TRANSFORM),
	UnionInit(Attributes, Collision, &ComponentTransformAttr)
};

const struct ComponentImplType ComponentPointCollisionSphereImpl = {
	ExprInit(Base, TypeInit(Create, &PointCollisionSphereCreate), TypeInit(Destroy, &PointCollisionSphereDestroy)),
	TypeInit(Type, COMPONENT_TYPE_COLLISION),
	UnionInit(Attributes, Collision, &ComponentCollisionSphereAttr)
};

const struct ComponentImplType ComponentPointPhysicsImpl = {
	ExprInit(Base, TypeInit(Create, &PointPhysicsCreate), TypeInit(Destroy, &PointPhysicsDestroy)),
	TypeInit(Type, COMPONENT_TYPE_PHYSICS),
	UnionInit(Attributes, Physics, &ComponentPhysicsAttr)
};

struct EntityFactoryType EntityPointFactory = {
	ENTITY_TYPE_POINT,
	TypeInit(Create, &PointCreate),
	TypeInit(Destroy, &PointDestroy),
	TypeInit(InitializeImpl, &PointFactoryInitialize),
	TypeInit(DestroyImpl, &PointFactoryDestroy),
	TypeInit(EntityPool, NULL),
	TypeInit(EntityFreeIds, NULL),
	TypeInit(ComponentMap, NULL),


#	if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
		TypeInit(ComponentDataMask,
			EntityFactoryComponentDataSet(COMPONENT_DATA_BASE) |
			EntityFactoryComponentDataSet(COMPONENT_DATA_TRANSFORM) |
			EntityFactoryComponentDataSet(COMPONENT_DATA_COLLISION_SPHERE) |
			EntityFactoryComponentDataSet(COMPONENT_DATA_PHYSICS) |
			EntityFactoryComponentDataSet(COMPONENT_DATA_RENDER)
		),

		ExprInit(ComponentTypes,
			{ &ComponentPointBaseImpl },
			{ &ComponentPointTransformImpl },
			{ NULL },
			{ NULL },
			{ &ComponentPointCollisionSphereImpl },
			{ NULL },
			{ NULL },
			{ &ComponentPointPhysicsImpl },
			{ &ComponentPointRenderImpl },
			{ NULL },
			{ NULL }
		)
#	else
		TypeInit(ComponentDataMask,
			EntityFactoryComponentDataSet(COMPONENT_DATA_BASE) |
			EntityFactoryComponentDataSet(COMPONENT_DATA_TRANSFORM) |
			EntityFactoryComponentDataSet(COMPONENT_DATA_COLLISION_SPHERE) |
			EntityFactoryComponentDataSet(COMPONENT_DATA_PHYSICS)
		),

		ExprInit(ComponentTypes,
			{ &ComponentPointBaseImpl },
			{ &ComponentPointTransformImpl },
			{ NULL },
			{ NULL },
			{ &ComponentPointCollisionSphereImpl },
			{ NULL },
			{ NULL },
			{ &ComponentPointPhysicsImpl },
			{ NULL },
			{ NULL },
			{ NULL }
		)
#	endif
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize component pool of point factory
////////////////////////////////////////////////////////////
bool PointFactoryInitialize()
{
	// Initialize base components
	if (!EntityFactoryCreateComponents(&EntityPointFactory,
		COMPONENT_DATA_BASE, sizeof(struct PointComponentBaseData)))
	{
		// Error: Invalid base allocation
		return false;
	}

	// Initialize transform components
	if (!EntityFactoryCreateComponents(&EntityPointFactory,
		COMPONENT_DATA_TRANSFORM, COMPONENT_DATA_LENGTH_DEFAULT))
	{
		// Error: Invalid transform allocation
		return false;
	}

	// Initialize collision components
	if (!EntityFactoryCreateComponents(&EntityPointFactory,
		COMPONENT_DATA_COLLISION_SPHERE, COMPONENT_DATA_LENGTH_DEFAULT))
	{
		// Error: Invalid collision allocation
		return false;
	}

	// Initialize physics components
	if (!EntityFactoryCreateComponents(&EntityPointFactory,
		COMPONENT_DATA_PHYSICS, COMPONENT_DATA_LENGTH_DEFAULT))
	{
		// Error: Invalid physics allocation
		return false;
	}

	// Initialize render components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
		if (!PointFactoryInitializeRender())
		{
			// Error: Invalid render allocation
			return false;
		}
	#endif

	return true;
}

////////////////////////////////////////////////////////////
/// Destroy component pool of point factory
////////////////////////////////////////////////////////////
void PointFactoryDestroy()
{
	// Destroy base components
	EntityFactoryDestroyComponents(&EntityPointFactory, COMPONENT_DATA_BASE);

	// Destroy transform components
	EntityFactoryDestroyComponents(&EntityPointFactory, COMPONENT_DATA_TRANSFORM);

	// Destroy collision components
	EntityFactoryDestroyComponents(&EntityPointFactory, COMPONENT_DATA_COLLISION_SPHERE);

	// Destroy physics components
	EntityFactoryDestroyComponents(&EntityPointFactory, COMPONENT_DATA_PHYSICS);

	// Destroy render components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
		PointFactoryDestroyRender();
	#endif
}

////////////////////////////////////////////////////////////
/// Create a point
////////////////////////////////////////////////////////////
struct EntityType * PointCreate(struct EntityType * Entity)
{
	if (Entity)
	{

		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Create a base component of a point
////////////////////////////////////////////////////////////
struct EntityType * PointBaseCreate(struct EntityType * Entity)
{
	if (Entity)
	{
		// Obtain base component data reference
		struct ComponentType * Base = EntityComponentBase(Entity);
		struct PointComponentBaseData * BaseData = ComponentDataBase(Base, struct PointComponentBaseData);

		// Initialize components

		// Set default base name for point
		sprintf(BaseData->Name, "Point <%d>", Entity->Index);

		// Set default base size for point
		BaseData->Size = POINT_SIZE_DEFAULT;

		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Create a transform component of a point
////////////////////////////////////////////////////////////
struct EntityType * PointTransformCreate(struct EntityType * Entity)
{
	if (Entity)
	{
		// Default range
		const float DefaultRange = 512.0f;

		// Obtain base component data reference
		struct ComponentTransformData * TransformData = ComponentDataTransform(EntityComponentTransform(Entity));

		// Randomize position
		#define FloatRandom(Range)	((float)rand() / (float)(RAND_MAX)) * Range

		TransformData->Position.x = FloatRandom(DefaultRange);
		TransformData->Position.y = FloatRandom(DefaultRange);
		TransformData->Position.z = FloatRandom(DefaultRange);

		#undef FloatRandom

		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Create a collision shapere component of a point
////////////////////////////////////////////////////////////
struct EntityType * PointCollisionSphereCreate(struct EntityType * Entity)
{
	if (Entity)
	{
		// Create transform component data reference
		struct ComponentTransformData * TransformData = ComponentDataTransform(EntityComponentTransform(Entity));

		// Create collision component data reference
		struct ComponentCollisionSphereData * CollisionData = ComponentDataCollisionSphere(EntityComponentCollisionSphere(Entity));

		// Set default bounding sphere size
		CollisionData->Sphere.Radius = POINT_SIZE_DEFAULT;

		// Set default bounding sphere position
		Vector3fCopy(&CollisionData->Sphere.Center, &TransformData->Position);

		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Create a physics component of a point
////////////////////////////////////////////////////////////
struct EntityType * PointPhysicsCreate(struct EntityType * Entity)
{
	if (Entity)
	{
		// Create physics component data reference
		struct ComponentPhysicsData * PhysicsData = ComponentDataPhysics(EntityComponentPhysics(Entity));

		// Set defaut physics values
		PhysicsData->Mass = POINT_MASS_DEFAULT;

		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Initialize point properties
////////////////////////////////////////////////////////////
struct EntityType * PointInitialize(struct EntityType * Entity, char * Name, float Size)
{
	if (Entity)
	{
		// Get base component and obtain data reference
		struct ComponentType * Base = EntityComponentBase(Entity);
		struct PointComponentBaseData * BaseData = ComponentDataBase(Base, struct PointComponentBaseData);

		// Set base name for point
		if (Name)
		{
			sprintf(BaseData->Name, "%s <%d>", Name, Entity->Index);
		}

		if (Size <= 0.0f)
		{
			// Set default base size for point
			BaseData->Size = POINT_SIZE_DEFAULT;
		}
		else
		{
			// Set base size for point
			BaseData->Size = Size;
		}

		// Initialize render component by default
		#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
			Entity = PointRenderInitialize(Entity, NULL);
		#endif
	}

	return Entity;
}

////////////////////////////////////////////////////////////
/// Destroy a point
////////////////////////////////////////////////////////////
void PointDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		// ..
	}
}

////////////////////////////////////////////////////////////
/// Destroy a point base component
////////////////////////////////////////////////////////////
void PointBaseDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		// Get base component
		struct ComponentType * Base = EntityComponentBase(Entity);

		// ..
	}
}

////////////////////////////////////////////////////////////
/// Destroy a point transform component
////////////////////////////////////////////////////////////
void PointTransformDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		// Get transform component
		struct ComponentType * Transform = EntityComponentTransform(Entity);

		// ..
	}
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

////////////////////////////////////////////////////////////
/// Destroy a point physics component
////////////////////////////////////////////////////////////
void PointPhysicsDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		// Get physics component
		struct ComponentType * Physics = EntityComponentPhysics(Entity);

		// ..
	}
}

////////////////////////////////////////////////////////////
/// Update a point
////////////////////////////////////////////////////////////
void PointUpdate(struct EntityType * Entity, float ElapsedTime)
{
	// Nothing to update in base component
}
