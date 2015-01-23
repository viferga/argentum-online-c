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
#include <World/Point.h>
#include <stdio.h> // For sprintf

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
struct EntityFactoryType EntityPointFactory = {
	ENTITY_TYPE_POINT,
	TypeInit(Create, &PointCreate),
	TypeInit(Destroy, &PointDestroy),
	TypeInit(InitializeImpl, &PointFactoryInitialize),
	TypeInit(DestroyImpl, &PointFactoryDestroy),
	NULL,
	NULL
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
		// Create components

		// Create base component and obtain data reference
		struct ComponentType * Base = EntityCreateComponent(Entity, COMPONENT_DATA_BASE);
		struct PointComponentBaseData * BaseData = (struct PointComponentBaseData *)ComponentDataBase(Base);

		// Create transform component and obtain data reference
		struct ComponentType * Transform = EntityCreateComponent(Entity, COMPONENT_DATA_TRANSFORM);
		struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

		// Create collision component and obtain data reference
		struct ComponentType * Collision = EntityCreateComponent(Entity, COMPONENT_DATA_COLLISION_SPHERE);
		struct ComponentCollisionSphereData * CollisionData = ComponentDataCollisionSphere(Collision);

		// Create physics component and obtain data reference
		struct ComponentType * Physics = EntityCreateComponent(Entity, COMPONENT_DATA_PHYSICS);

		// Attach components

		// Attach base component
		EntityAttachComponent(Entity, Base);

		// Attach transform component
		EntityAttachComponent(Entity, Transform);

		// Attach collision component
		EntityAttachComponent(Entity, Collision);

		// Attach physics component
		EntityAttachComponent(Entity, Physics);

		// Initialize components

		// Set default base name for point
		sprintf(BaseData->Name, "Point <%d>", Entity->Index);

		// Set default base size for point
		BaseData->Size = POINT_SIZE_DEFAULT;

		// Set default bounding sphere size
		CollisionData->Sphere->Radius = POINT_SIZE_DEFAULT;

		// Set default bounding sphere position
		Vector3fCopy(&CollisionData->Sphere->Center, &TransformData->Position);

		// Create render component
		#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
			Entity = PointRenderCreate(Entity);
		#endif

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
		struct PointComponentBaseData * BaseData = (struct PointComponentBaseData *)ComponentDataBase(Base);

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
		// Get components

		// Get base component
		struct ComponentType * Base = EntityComponentBase(Entity);

		// Get transform component
		struct ComponentType * Transform = EntityComponentTransform(Entity);

		// Get collision component
		struct ComponentType * Collision = EntityComponentCollision(Entity);

		// Get physics component
		struct ComponentType * Physics = EntityComponentPhysics(Entity);

		// Detach components

		// Detach base component
		EntityDetachComponent(Entity, Base);

		// Detach transform component
		EntityDetachComponent(Entity, Transform);

		// Detach collision component
		EntityDetachComponent(Entity, Collision);

		// Detach physics component
		EntityDetachComponent(Entity, Physics);

		// Destroy components

		// Destroy base component
		if (!EntityDestroyComponent(Entity, Base))
		{
			// Error: Invalid destruction of base component
		}

		// Destroy transform component
		if (!EntityDestroyComponent(Entity, Transform))
		{
			// Error: Invalid destruction of transform component
		}

		// Destroy collision component
		if (!EntityDestroyComponent(Entity, Collision))
		{
			// Error: Invalid destruction of collision component
		}

		// Destroy physics component
		if (!EntityDestroyComponent(Entity, Physics))
		{
			// Error: Invalid destruction of physics component
		}

		// Destroy render component
		#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
			PointRenderDestroy(Entity);
		#endif
	}
}

////////////////////////////////////////////////////////////
/// Update a point
////////////////////////////////////////////////////////////
void PointUpdate(struct EntityType * Entity, float ElapsedTime)
{
	// Nothing to update in base component
}
