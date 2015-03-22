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

#ifndef WORLD_ENTITY_H
#define WORLD_ENTITY_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <System/DataTypes/Vector.h>
#include <System/DataTypes/Set.h>
#include <System/DataTypes/List.h>
#include <System/DataTypes/HashMap.h>

#include <World/Build.h>
#include <World/Component.h>

#include <World/EntityTransform.h>
#include <World/EntityCollision.h>
#include <World/EntityPhysics.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define ENTITY_TYPE_TERRAIN			0x00
#define ENTITY_TYPE_TRIGGER			0x01
#define ENTITY_TYPE_MODEL			0x02
#define ENTITY_TYPE_LIGHT			0x03
#define ENTITY_TYPE_PARTICLE		0x04
#define ENTITY_TYPE_POINT			0x05

#define ENTITY_TYPE_COUNT			0x06

#define ENTITY_INDEX_INVALID		SET_HASH_INVALID

////////////////////////////////////////////////////////////
// Data structure
////////////////////////////////////////////////////////////
struct ComponentTypesImplElement;

typedef struct ComponentTypesImplElement ComponentTypesImpl[COMPONENT_DATA_SIZE];

struct ComponentPoolType
{
	Vector				Components;								//< Vector holding contigously all components
	Vector				Table;									//< Table mapping static ids to dynamic ids (elements of component vector)
	List				FreeIds;								//< List holding free static ids of the index table
};

struct EntityFactoryType
{
	uint32				Type;									//< Entity factory type
	struct EntityType *	(*Create)(struct EntityType * Entity);	//< Attaches all components to an entity	
	void				(*Destroy)(struct EntityType * Entity);	//< Deataches all components of an entity
	bool				(*InitializeImpl)();					//< Initialize pool of vectors of entity entity factory
	void				(*DestroyImpl)();						//< Destroy pool of vectors of entity factory
	Set					EntityPool;								//< Container holding entity data
	List				EntityFreeIds;							//< Container holding free ids
	HashMap				ComponentMap;							//< Holds arrays of components (pool) sorted by data type
	uint32				ComponentDataMask;						//< Holds the mask of component data types
	ComponentTypesImpl	ComponentTypes;							//< Pointer to derived component types
};

extern struct EntityFactoryType * EntityFactoryList[ENTITY_TYPE_COUNT];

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

typedef SetHashType EntityIdType;

struct EntityIdPairType
{
	uint32			Type;
	EntityIdType	Id;
};

struct EntityType
{
	EntityIdType				Index;				//< Entity index
	HashMap						Components;			//< Base components
	struct EntityFactoryType *	Factory;			//< Entity factory
};

////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////
#define EntityComponent(Entity, DataTypeId) \
	EntityFactoryGetComponent(Entity->Factory, DataTypeId, (ComponentIdType)HashMapGet(Entity->Components, (void *)DataTypeId))

#define EntityComponentBase(Entity)					EntityComponent(Entity, COMPONENT_DATA_BASE)
#define EntityComponentTransform(Entity)			EntityComponent(Entity, COMPONENT_DATA_TRANSFORM)
#define EntityComponentCollision(Entity)			EntityComponent(Entity, COMPONENT_DATA_COLLISION)
#define EntityComponentCollisionBox(Entity)			EntityComponent(Entity, COMPONENT_DATA_COLLISION_BOX)
#define EntityComponentCollisionSphere(Entity)		EntityComponent(Entity, COMPONENT_DATA_COLLISION_SPHERE)
#define EntityComponentCollisionFrustum(Entity)		EntityComponent(Entity, COMPONENT_DATA_COLLISION_FRUSTUM)
#define EntityComponentAnimation(Entity)			EntityComponent(Entity, COMPONENT_DATA_ANIMATION)
#define EntityComponentPhysics(Entity)				EntityComponent(Entity, COMPONENT_DATA_PHYSICS)
#define EntityComponentRender(Entity)				EntityComponent(Entity, COMPONENT_DATA_RENDER)
#define EntityComponentOcclusion(Entity)			EntityComponent(Entity, COMPONENT_DATA_OCCLUSION)
#define EntityComponentSound(Entity)				EntityComponent(Entity, COMPONENT_DATA_SOUND)


#define EntityFactoryComponentDataSet(Type)			0x01 << Type
#define EntityFactoryComponentDataGet(Mask, Type)	Mask & (EntityFactoryComponentDataSet(Type))

#define EntityComponentDataType(Entity, Type)		EntityFactoryComponentDataGet(Entity->Factory->ComponentDataMask, Type)

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize all entity factories
////////////////////////////////////////////////////////////
void EntitySystemInitialize();

////////////////////////////////////////////////////////////
/// Destroy all entity factories
////////////////////////////////////////////////////////////
void EntitySystemDestroy();

////////////////////////////////////////////////////////////
/// Initialize a factory
////////////////////////////////////////////////////////////
void EntityFactoryInitialize(struct EntityFactoryType * EntityFactory);

////////////////////////////////////////////////////////////
/// Destroy a factory from memory
////////////////////////////////////////////////////////////
void EntityFactoryDestroy(struct EntityFactoryType * EntityFactory);

////////////////////////////////////////////////////////////
/// Create a component vector into a factory
////////////////////////////////////////////////////////////
bool EntityFactoryCreateComponents(struct EntityFactoryType * EntityFactory, uint32 DataType, uint32 DerivedSize);

////////////////////////////////////////////////////////////
/// Get component from entity factory
////////////////////////////////////////////////////////////
struct ComponentType * EntityFactoryGetComponent(struct EntityFactoryType * EntityFactory, uint32 DataType, ComponentIdType ComponentId);

////////////////////////////////////////////////////////////
/// Destroy component vector from a factory
////////////////////////////////////////////////////////////
void EntityFactoryDestroyComponents(struct EntityFactoryType * EntityFactory, uint32 DataType);

////////////////////////////////////////////////////////////
/// Create an entity in a factory
////////////////////////////////////////////////////////////
struct EntityType * EntityFactoryCreateEntity(struct EntityFactoryType * EntityFactory);

////////////////////////////////////////////////////////////
/// Destroy an entity from a factory
////////////////////////////////////////////////////////////
bool EntityFactoryDestroyEntity(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Create an entity
////////////////////////////////////////////////////////////
EntityIdType EntityCreate(uint32 Type);

////////////////////////////////////////////////////////////
/// Get entity from factory
////////////////////////////////////////////////////////////
struct EntityType * EntityGet(uint32 Type, EntityIdType EntityId);

////////////////////////////////////////////////////////////
/// Destroy an entity
////////////////////////////////////////////////////////////
void EntityDestroy(uint32 Type, EntityIdType EntityId);

////////////////////////////////////////////////////////////
/// Creates a component in the factory
////////////////////////////////////////////////////////////
ComponentIdType EntityCreateComponent(struct EntityType * Entity, uint32 DataType);

////////////////////////////////////////////////////////////
/// Destroy a component of the factory
////////////////////////////////////////////////////////////
bool EntityDestroyComponent(struct EntityType * Entity, uint32 DataType, ComponentIdType ComponentId);

////////////////////////////////////////////////////////////
/// Attach component to an entity
////////////////////////////////////////////////////////////
void EntityAttachComponent(struct EntityType * Entity, struct ComponentType * Component);

////////////////////////////////////////////////////////////
/// Detach component to an entity
////////////////////////////////////////////////////////////
void EntityDetachComponent(struct EntityType * Entity, struct ComponentType * Component);

#endif // WORLD_ENTITY_H
