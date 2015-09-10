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
// Definitions
////////////////////////////////////////////////////////////
#define MODEL_COMPONENT_MASK \
		EntityComponentMaskDefine( \
			(WORLD_BUILD_TYPE_BASE, COMPONENT_DATA_BASE), \
			(WORLD_BUILD_TYPE_TRANSFORM, COMPONENT_DATA_TRANSFORM), \
			(WORLD_BUILD_TYPE_COLLISION, COMPONENT_DATA_COLLISION_SPHERE), \
			(WORLD_BUILD_TYPE_ANIMATION, COMPONENT_DATA_ANIMATION), \
			(WORLD_BUILD_TYPE_PHYSICS, COMPONENT_DATA_PHYSICS), \
			(WORLD_BUILD_TYPE_RENDER, COMPONENT_DATA_RENDER) \
		)

#define MODEL_COMPONENT_TYPES \
		EntityComponentTypesDefine( \
			(WORLD_BUILD_TYPE_BASE, COMPONENT_DATA_BASE, &ModelComponentBaseImpl), \
			(WORLD_BUILD_TYPE_TRANSFORM, COMPONENT_DATA_TRANSFORM, &ModelComponentTransformImpl), \
			(WORLD_BUILD_TYPE_COLLISION, COMPONENT_DATA_COLLISION, NULL), \
			(WORLD_BUILD_TYPE_COLLISION, COMPONENT_DATA_COLLISION_BOX, NULL), \
			(WORLD_BUILD_TYPE_COLLISION, COMPONENT_DATA_COLLISION_SPHERE, &ModelComponentCollisionImpl), \
			(WORLD_BUILD_TYPE_COLLISION, COMPONENT_DATA_COLLISION_FRUSTUM, NULL), \
			(WORLD_BUILD_TYPE_ANIMATION, COMPONENT_DATA_ANIMATION, &ModelComponentAnimationImpl), \
			(WORLD_BUILD_TYPE_PHYSICS, COMPONENT_DATA_PHYSICS, &ModelComponentPhysicsImpl), \
			(WORLD_BUILD_TYPE_RENDER, COMPONENT_DATA_RENDER, &ModelComponentRenderImpl), \
			(WORLD_BUILD_TYPE_OCCLUSION, COMPONENT_DATA_OCCLUSION, NULL), \
			(WORLD_BUILD_TYPE_SOUND, COMPONENT_DATA_SOUND, NULL) \
		)

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct EntityFactoryType EntityModelFactory = {
	ENTITY_TYPE_POINT,
	TypeInit(Create, &ModelCreate),
	TypeInit(Destroy, &ModelDestroy),
	TypeInit(InitializeImpl, &ModelFactoryInitialize),
	TypeInit(DestroyImpl, &ModelFactoryDestroy),
	TypeInit(EntityPool, NULL),
	TypeInit(EntityFreeIds, NULL),
	TypeInit(ComponentMap, NULL),
	TypeInit(ComponentDataMask, MODEL_COMPONENT_MASK),
	ExprInit(ComponentTypes, MODEL_COMPONENT_TYPES)
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize component pool of model factory
////////////////////////////////////////////////////////////
bool ModelFactoryInitialize()
{
	// Initialize base components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_BASE)
		if (!ModelFactoryInitializeBase())
		{
			// Error: Invalid base allocation
			return false;
		}
	#endif

	// Initialize transform components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_TRANSFORM)
		if (!ModelFactoryInitializeTransform())
		{
			// Error: Invalid transform allocation
			return false;
		}
	#endif

	// Initialize collision components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_COLLISION)
		if (!ModelFactoryInitializeCollision())
		{
			// Error: Invalid collision allocation
			return false;
		}
	#endif

	// Initialize animation components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_ANIMATION)
		if (!ModelFactoryInitializeAnimation())
		{
			// Error: Invalid animation allocation
			return false;
		}
	#endif

	// Initialize physics components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_PHYSICS)
		if (!ModelFactoryInitializePhysics())
		{
			// Error: Invalid physics allocation
			return false;
		}
	#endif

	// Initialize render components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
		if (!ModelFactoryInitializeRender())
		{
			// Error: Invalid render allocation
			return false;
		}
	#endif

	return true;
}

////////////////////////////////////////////////////////////
/// Get model factory instance
////////////////////////////////////////////////////////////
struct EntityFactoryType * ModelFactoryGet()
{
	return &EntityModelFactory;
}

////////////////////////////////////////////////////////////
/// Destroy component pool of model factory
////////////////////////////////////////////////////////////
void ModelFactoryDestroy()
{
	// Destroy base components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_BASE)
		ModelFactoryDestroyBase();
	#endif

	// Destroy transform components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_TRANSFORM)
		ModelFactoryDestroyTransform();
	#endif

	// Destroy collision components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_COLLISION)
		ModelFactoryDestroyCollision();
	#endif

	// Destroy animation components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_ANIMATION)
		ModelFactoryDestroyAnimation();
	#endif

	// Destroy physics components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_PHYSICS)
		ModelFactoryDestroyPhysics();
	#endif

	// Destroy render components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
		ModelFactoryDestroyRender();
	#endif
}

////////////////////////////////////////////////////////////
/// Create a model
////////////////////////////////////////////////////////////
struct EntityType * ModelCreate(struct EntityType * Entity)
{
	if (Entity)
	{


		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy a model
////////////////////////////////////////////////////////////
void ModelDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		// ..
	}
}
