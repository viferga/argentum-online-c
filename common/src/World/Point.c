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
// Definitions
////////////////////////////////////////////////////////////
#define POINT_COMPONENT_MASK \
		EntityComponentMaskDefine( \
			(WORLD_BUILD_TYPE_BASE, COMPONENT_DATA_BASE), \
			(WORLD_BUILD_TYPE_TRANSFORM, COMPONENT_DATA_TRANSFORM), \
			(WORLD_BUILD_TYPE_COLLISION, COMPONENT_DATA_COLLISION_SPHERE), \
			(WORLD_BUILD_TYPE_PHYSICS, COMPONENT_DATA_PHYSICS), \
			(WORLD_BUILD_TYPE_RENDER, COMPONENT_DATA_RENDER) \
		)

#define POINT_COMPONENT_TYPES \
		EntityComponentTypesDefine( \
			(WORLD_BUILD_TYPE_BASE, COMPONENT_DATA_BASE, &ComponentPointBaseImpl), \
			(WORLD_BUILD_TYPE_TRANSFORM, COMPONENT_DATA_TRANSFORM, &ComponentPointTransformImpl), \
			(WORLD_BUILD_TYPE_COLLISION, COMPONENT_DATA_COLLISION, NULL), \
			(WORLD_BUILD_TYPE_COLLISION, COMPONENT_DATA_COLLISION_BOX, NULL), \
			(WORLD_BUILD_TYPE_COLLISION, COMPONENT_DATA_COLLISION_SPHERE, &ComponentPointCollisionSphereImpl), \
			(WORLD_BUILD_TYPE_COLLISION, COMPONENT_DATA_COLLISION_FRUSTUM, NULL), \
			(WORLD_BUILD_TYPE_ANIMATION, COMPONENT_DATA_ANIMATION, NULL), \
			(WORLD_BUILD_TYPE_PHYSICS, COMPONENT_DATA_PHYSICS, &ComponentPointPhysicsImpl), \
			(WORLD_BUILD_TYPE_RENDER, COMPONENT_DATA_RENDER, &ComponentPointRenderImpl), \
			(WORLD_BUILD_TYPE_OCCLUSION, COMPONENT_DATA_OCCLUSION, NULL), \
			(WORLD_BUILD_TYPE_SOUND, COMPONENT_DATA_SOUND, NULL) \
		)

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct EntityFactoryType EntityPointFactory = {
	ENTITY_TYPE_POINT,
	TypeInit(Create, &PointCreate),
	TypeInit(Destroy, &PointDestroy),
	TypeInit(InitializeImpl, &PointFactoryInitialize),
	TypeInit(DestroyImpl, &PointFactoryDestroy),
	TypeInit(EntityPool, NULL),
	TypeInit(EntityFreeIds, NULL),
	TypeInit(ComponentMap, NULL),
	TypeInit(ComponentDataMask, POINT_COMPONENT_MASK),
    ExprInit(ComponentTypes, POINT_COMPONENT_TYPES)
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
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_BASE)
		if (!PointFactoryInitializeBase())
		{
			// Error: Invalid base allocation
			return false;
		}
	#endif

	// Initialize transform components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_TRANSFORM)
		if (!PointFactoryInitializeTransform())
		{
			// Error: Invalid transform allocation
			return false;
		}
	#endif

	// Initialize collision components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_COLLISION)
		if (!PointFactoryInitializeCollision())
		{
			// Error: Invalid collision allocation
			return false;
		}
	#endif

	// Initialize physics components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_PHYSICS)
		if (!PointFactoryInitializePhysics())
		{
			// Error: Invalid physics allocation
			return false;
		}
	#endif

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
/// Get point factory instance
////////////////////////////////////////////////////////////
struct EntityFactoryType * PointFactoryGet()
{
	return &EntityPointFactory;
}

////////////////////////////////////////////////////////////
/// Destroy component pool of point factory
////////////////////////////////////////////////////////////
void PointFactoryDestroy()
{
	// Destroy base components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_BASE)
		PointFactoryDestroyBase();
	#endif

	// Destroy transform components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_TRANSFORM)
		PointFactoryDestroyTransform();
	#endif

	// Destroy collision components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_COLLISION)
		PointFactoryDestroyCollision();
	#endif

	// Destroy physics components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_PHYSICS)
		PointFactoryDestroyPhysics();
	#endif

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
/// Destroy a point
////////////////////////////////////////////////////////////
void PointDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		// ..
	}
}

