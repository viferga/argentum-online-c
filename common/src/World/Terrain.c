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
#include <World/Terrain.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define TERRAIN_COMPONENT_MASK \
		EntityComponentMaskDefine( \
			(WORLD_BUILD_TYPE_BASE, COMPONENT_DATA_BASE), \
			(WORLD_BUILD_TYPE_TRANSFORM, COMPONENT_DATA_TRANSFORM), \
			(WORLD_BUILD_TYPE_COLLISION, COMPONENT_DATA_COLLISION), \
			(WORLD_BUILD_TYPE_PHYSICS, COMPONENT_DATA_PHYSICS), \
			(WORLD_BUILD_TYPE_RENDER, COMPONENT_DATA_RENDER), \
			(WORLD_BUILD_TYPE_OCCLUSION, COMPONENT_DATA_OCCLUSION), \
			(WORLD_BUILD_TYPE_SOUND, COMPONENT_DATA_SOUND) \
		)

#define TERRAIN_COMPONENT_TYPES \
		EntityComponentTypesDefine( \
			(WORLD_BUILD_TYPE_BASE, COMPONENT_DATA_BASE, &ComponentTerrainBaseImpl), \
			(WORLD_BUILD_TYPE_TRANSFORM, COMPONENT_DATA_TRANSFORM, &ComponentTerrainTransformImpl), \
			(WORLD_BUILD_TYPE_COLLISION, COMPONENT_DATA_COLLISION, &ComponentTerrainCollisionImpl), \
			(WORLD_BUILD_TYPE_COLLISION, COMPONENT_DATA_COLLISION_BOX, NULL), \
			(WORLD_BUILD_TYPE_COLLISION, COMPONENT_DATA_COLLISION_SPHERE, NULL), \
			(WORLD_BUILD_TYPE_COLLISION, COMPONENT_DATA_COLLISION_FRUSTUM, NULL), \
			(WORLD_BUILD_TYPE_ANIMATION, COMPONENT_DATA_ANIMATION, NULL), \
			(WORLD_BUILD_TYPE_PHYSICS, COMPONENT_DATA_PHYSICS, &ComponentTerrainPhysicsImpl), \
			(WORLD_BUILD_TYPE_RENDER, COMPONENT_DATA_RENDER, &ComponentTerrainRenderImpl), \
			(WORLD_BUILD_TYPE_OCCLUSION, COMPONENT_DATA_OCCLUSION, &ComponentTerrainOcclusionImpl), \
			(WORLD_BUILD_TYPE_SOUND, COMPONENT_DATA_SOUND, &ComponentTerrainSoundImpl) \
		)

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct EntityFactoryType EntityTerrainFactory = {
	ENTITY_TYPE_TERRAIN,
	TypeInit(Create, &TerrainCreate),
	TypeInit(Destroy, &TerrainDestroy),
	TypeInit(InitializeImpl, &TerrainFactoryInitialize),
	TypeInit(DestroyImpl, &TerrainFactoryDestroy),
	TypeInit(EntityPool, NULL),
	TypeInit(EntityFreeIds, NULL),
	TypeInit(ComponentMap, NULL),
	TypeInit(ComponentDataMask, TERRAIN_COMPONENT_MASK),
	ExprInit(ComponentTypes, TERRAIN_COMPONENT_TYPES)
};

////////////////////////////////////////////////////////////
/// Initialize component pool of terrain factory
////////////////////////////////////////////////////////////
bool TerrainFactoryInitialize()
{
	// Initialize base components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_BASE)
		if (!TerrainFactoryInitializeBase())
		{
			// Error: Invalid base allocation
			return false;
		}
	#endif

	// Initialize transform components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_TRANSFORM)
		if (!TerrainFactoryInitializeTransform())
		{
			// Error: Invalid transform allocation
			return false;
		}
	#endif

	// Initialize collision components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_COLLISION)
		if (!TerrainFactoryInitializeCollision())
		{
			// Error: Invalid collision allocation
			return false;
		}
	#endif

	// Initialize physics components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_PHYSICS)
		if (!TerrainFactoryInitializePhysics())
		{
			// Error: Invalid physics allocation
			return false;
		}
	#endif

	// Initialize render components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
		if (!TerrainFactoryInitializeRender())
		{
			// Error: Invalid render allocation
			return false;
		}
	#endif

	// Initialize occlusion components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_OCCLUSION)
		if (!TerrainFactoryInitializeOcclusion())
		{
			// Error: Invalid occlusion allocation
			return false;
		}
	#endif

	// Initialize sound components
    #if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_SOUND)
		if (!TerrainFactoryInitializeSound())
		{
			// Error: Invalid sound allocation
			return false;
		}
    #endif

	return true;
}

////////////////////////////////////////////////////////////
/// Get terrain factory instance
////////////////////////////////////////////////////////////
struct EntityFactoryType * TerrainFactoryGet()
{
    return &EntityTerrainFactory;
}

////////////////////////////////////////////////////////////
/// Destroy component pool of terrain factory
////////////////////////////////////////////////////////////
void TerrainFactoryDestroy()
{
	// Destroy base components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_BASE)
		TerrainFactoryDestroyBase();
	#endif

	// Destroy transform components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_TRANSFORM)
		TerrainFactoryDestroyTransform();
	#endif

	// Destroy collision components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_COLLISION)
		TerrainFactoryDestroyCollision();
	#endif

	// Destroy physics components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_PHYSICS)
		TerrainFactoryDestroyPhysics();
	#endif

	// Destroy render components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
		TerrainFactoryDestroyRender();
	#endif

	// Destroy occlusion components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_OCCLUSION)
        TerrainFactoryDestroyOcclusion();
	#endif

	// Destroy sound components
    #if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_SOUND)
        TerrainFactoryDestroySound();
    #endif
}

////////////////////////////////////////////////////////////
/// Create a terrain
////////////////////////////////////////////////////////////
struct EntityType * TerrainCreate(struct EntityType * Entity)
{
	if (Entity)
	{


		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy a terrain
////////////////////////////////////////////////////////////
void TerrainDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		// ..
	}
}
