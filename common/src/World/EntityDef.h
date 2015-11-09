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

#ifndef WORLD_ENTITY_DEFINITIONS_H
#define WORLD_ENTITY_DEFINITIONS_H

////////////////////////////////////////////////////////////
/// Entity can be seen as this example {
///
/// #define TERRAIN_COMPONENT_DATA	COMPONENT_DATA_TRANSFORM |
///									COMPONENT_DATA_COLLISION | COMPONENT_DATA_COLLISION_BOX |
///									COMPONENT_DATA_RENDER |
///									COMPONENT_DATA_OCCLUSION |
///									COMPONENT_DATA_SOUND
///
/// struct TerrainType
/// {
/// 	struct ComponentTransformData	Transform;
/// 	struct ComponentCollisionData	Collision;
/// 	struct ComponentRenderData		Render;
/// 	struct ComponentOcclusionData	Occlusion;
/// 	struct ComponentSoundData		Sound;
/// };
///
/// struct EntityType Terrain = {
///		Index, TERRAIN_COMPONENT_DATA, [ struct TerrainType ]
/// };
///
/// }
///
/// This would be the typical hierarchical model now removed by
///	composition model. Now entity is only a container holding
///	a map to its attached components that can be managed
///	by a factory (or manager).
///
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Portability/Type.h>

#include <Preprocessor/If.h>
#include <Preprocessor/For.h>

#include <DataType/Vector.h>
#include <DataType/Set.h>
#include <DataType/List.h>
#include <DataType/HashMap.h>

#include <World/ComponentDef.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define ENTITY_TYPE_TERRAIN			0x00
#define ENTITY_TYPE_TRIGGER			0x01
#define ENTITY_TYPE_MODEL			0x02
#define ENTITY_TYPE_LIGHT			0x03
#define ENTITY_TYPE_PARTICLE		0x04
#define ENTITY_TYPE_POINT			0x05
#define ENTITY_TYPE_CAMERA			0x06

#define ENTITY_TYPE_COUNT			0x07
#define ENTITY_TYPE_INVALID         UINTEGER_MAX_RANGE

#define ENTITY_INDEX_INVALID		SET_HASH_INVALID

////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////

// todo: - WORLD_BUILD_TYPE_IS is not working properly, solve it (implement comparison [equality] preprocessor module)
#define EntityComponentMask(BuildType, DataType) \
	PREPROCESSOR_IF(/*WORLD_BUILD_TYPE_IS(BuildType)*/ 1, | EntityFactoryComponentDataSet(DataType), PREPROCESSOR_EMPTY_SYMBOL)

#define EntityComponentMaskDefine(...) \
	COMPONENT_DATA_MASK_EMPTY PREPROCESSOR_FOR_EACH_TUPLE(EntityComponentMask, __VA_ARGS__)

#define EntityComponentTypes(BuildType, DataType, Pointer) \
	PREPROCESSOR_IF(/*WORLD_BUILD_TYPE_IS(BuildType)*/ 1, ArrayInit(DataType, Pointer), ArrayInit(DataType, NULL)),

#define EntityComponentTypesDefine(...) \
	PREPROCESSOR_ARGS_LAST_REMOVE(PREPROCESSOR_FOR_EACH_TUPLE(EntityComponentTypes, __VA_ARGS__))


////////////////////////////////////////////////////////////
// Type definitions
////////////////////////////////////////////////////////////
struct ComponentTypesImplElement;

typedef struct ComponentTypesImplElement ComponentTypesImpl[COMPONENT_DATA_SIZE];

typedef SetHashType EntityIdType;

////////////////////////////////////////////////////////////
// Data structure
////////////////////////////////////////////////////////////
struct ComponentPoolType
{
	Vector				Components;								//< Vector holding contigously all components
	Vector				Table;									//< Table mapping static ids to dynamic ids (elements of component vector)
	List				FreeIds;								//< List holding free static ids of the index table
};

struct EntityFactoryType
{
	uinteger			Type;									//< Entity factory type
	struct EntityType *	(*Create)(struct EntityType * Entity);	//< Attaches all components to an entity
	void				(*Destroy)(struct EntityType * Entity);	//< Deataches all components of an entity
	bool				(*InitializeImpl)();					//< Initialize pool of vectors of entity entity factory
	void				(*DestroyImpl)();						//< Destroy pool of vectors of entity factory
	Set					EntityPool;								//< Container holding entity data
	List				EntityFreeIds;							//< Container holding free ids
	HashMap				ComponentMap;							//< Holds arrays of components (pool) sorted by data type
	uinteger			ComponentDataMask;						//< Holds the mask of component data types
	ComponentTypesImpl	ComponentTypes;							//< Pointer to derived component types
};

#endif // WORLD_ENTITY_DEFINITIONS_H
