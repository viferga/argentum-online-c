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
#include <World/ModelFactory.h>
#include <World/ModelLoader.h>

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_BASE)
#	include <World/ModelBase.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_TRANSFORM)
#	include <World/ModelTransform.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_COLLISION)
#	include <World/ModelCollision.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_PHYSICS)
#	include <World/ModelPhysics.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_ANIMATION)
#   include <World/ModelAnimation.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
#	include <World/ModelRender.h>
#endif

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define MODEL_FACTORY_COMPONENTS \
		(WORLD_BUILD_TYPE_BASE, COMPONENT_DATA_BASE, \
			ModelComponentBaseSize), \
		(WORLD_BUILD_TYPE_TRANSFORM, COMPONENT_DATA_TRANSFORM, \
			ModelComponentTransformSize), \
		(WORLD_BUILD_TYPE_COLLISION, COMPONENT_DATA_COLLISION_SPHERE, \
			ModelComponentCollisionSize), \
		(WORLD_BUILD_TYPE_ANIMATION, COMPONENT_DATA_ANIMATION, \
			ModelComponentAnimationSize), \
		(WORLD_BUILD_TYPE_PHYSICS, COMPONENT_DATA_PHYSICS, \
			ModelComponentPhysicsSize), \
		(WORLD_BUILD_TYPE_RENDER, COMPONENT_DATA_RENDER, \
			ModelComponentRenderSize, (ModelFactoryInitializeRenderCallback), (ModelFactoryDestroyRenderCallback))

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
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize component pool of model factory
////////////////////////////////////////////////////////////
bool ModelFactoryInitialize()
{
	// Create all component pools depending on build compilation
	EntityFactoryComponentCreateDefine(ModelFactoryGet(), MODEL_FACTORY_COMPONENTS)

	return true;
}

////////////////////////////////////////////////////////////
/// Get model factory instance
////////////////////////////////////////////////////////////
struct EntityFactoryType * ModelFactoryGet()
{
	static struct EntityFactoryType EntityModelFactory = {
		ENTITY_TYPE_MODEL,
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

	return &EntityModelFactory;
}

////////////////////////////////////////////////////////////
/// Destroy component pool of model factory
////////////////////////////////////////////////////////////
void ModelFactoryDestroy()
{
	// Destroy all component pools depending on build compilation
	EntityFactoryComponentDestroyDefine(ModelFactoryGet(), MODEL_FACTORY_COMPONENTS)
}
