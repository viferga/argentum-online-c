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

#ifndef WORLD_ENTITY_H
#define WORLD_ENTITY_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <World/EntityDef.h>

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_BASE)

#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_TRANSFORM)
#   include <World/EntityTransform.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_COLLISION)
#   include <World/EntityCollision.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_ANIMATION)
#   include <World/EntityAnimation.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_PHYSICS)
#   include <World/EntityPhysics.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
#   include <World/EntityRender.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_OCCLUSION)
#	include <World/EntityOcclusion.h>
#endif

#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_SOUND)
#	include <World/EntitySound.h>
#endif

////////////////////////////////////////////////////////////
// Data structure
////////////////////////////////////////////////////////////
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

#define EntityFactoryComponentDataSet(Type)			(0x01 << Type)
#define EntityFactoryComponentDataGet(Mask, Type)	(Mask & (EntityFactoryComponentDataSet(Type)))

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
EntityIdType EntityCreate(uinteger Type);

////////////////////////////////////////////////////////////
/// Get entity from factory
////////////////////////////////////////////////////////////
struct EntityType * EntityGet(uinteger Type, EntityIdType EntityId);

////////////////////////////////////////////////////////////
/// Destroy an entity
////////////////////////////////////////////////////////////
void EntityDestroy(uinteger Type, EntityIdType EntityId);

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
