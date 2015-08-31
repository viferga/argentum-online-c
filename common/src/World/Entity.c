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

#include <World/Terrain.h>
#include <World/Trigger.h>
#include <World/Model.h>
#include <World/Light.h>
#include <World/Particle.h>
#include <World/Point.h>
#include <World/Camera.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
typedef struct EntityFactoryType * (*EntityFactorySingleton)();

// todo: move to respective modules and implement it

struct EntityFactoryType EntityTriggerFactory = {
	ENTITY_TYPE_TRIGGER,
	TypeInit(Create, /*&EntityTriggerCreate*/ NULL),
	TypeInit(Create, /*&EntityTriggerDestroy*/ NULL),
	NULL,
	NULL,
	0
};

struct EntityFactoryType EntityLightFactory = {
	ENTITY_TYPE_LIGHT,
	TypeInit(Create, /*&EntityLightCreate*/ NULL),
	TypeInit(Destroy, /*&EntityLightDestroy*/ NULL),
	NULL,
	NULL,
	0
};

struct EntityFactoryType EntityModelFactory = {
	ENTITY_TYPE_MODEL,
	TypeInit(Create, /*&EntityModelCreate*/ NULL),
	TypeInit(Destroy, /*&EntityModelDestroy*/ NULL),
	NULL,
	NULL,
	0
};

struct EntityFactoryType EntityParticleFactory = {
	ENTITY_TYPE_PARTICLE,
	TypeInit(Create, /*&EntityParticleCreate*/ NULL),
	TypeInit(Destroy, /*&EntityParticleDestroy*/ NULL),
	NULL,
	NULL,
	0
};

EntityFactorySingleton
	EntityFactoryList[ENTITY_TYPE_COUNT] = {
		&TerrainFactoryGet,
		&TriggerFactoryGet,
		&ModelFactoryGet,
		&LightFactoryGet,
		&ParticleFactoryGet,
		&PointFactoryGet,
		&CameraFactoryGet
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Get hash from index of an entity
////////////////////////////////////////////////////////////
SetHashType EntityGetHash(void * EntityPtr)
{
	SetHashType Value = ((struct EntityType *)(EntityPtr))->Index;

	return Value;
}

////////////////////////////////////////////////////////////
/// Initialize all factories
////////////////////////////////////////////////////////////
void EntitySystemInitialize()
{
	uinteger i;

	// Initialize all factories
	for (i = 0; i < ENTITY_TYPE_COUNT; ++i)
	{
		EntityFactoryInitialize(EntityFactoryList[i]());
	}
}

////////////////////////////////////////////////////////////
/// Destroy all factories
////////////////////////////////////////////////////////////
void EntitySystemDestroy()
{
	uinteger i;

	// Destroy all factories
	for (i = 0; i < ENTITY_TYPE_COUNT; ++i)
	{
		EntityFactoryDestroy(EntityFactoryList[i]());
	}
}

////////////////////////////////////////////////////////////
/// Initialize a factory
////////////////////////////////////////////////////////////
void EntityFactoryInitialize(struct EntityFactoryType * EntityFactory)
{
	if (EntityFactory && EntityFactory->InitializeImpl)
	{
		// Create entity pool
		EntityFactory->EntityPool = SetCreateHashOnly(sizeof(struct EntityType), &EntityGetHash);

		if (EntityFactory->EntityPool)
		{
			// Create entity free ids list
			EntityFactory->EntityFreeIds = ListNew(sizeof(EntityIdType));

			// Create map of component pools
			if (EntityFactory->ComponentMap == NULL)
			{
				EntityFactory->ComponentMap = HashMapCreate();
			}

			// Initialize factory
			if (!EntityFactory->InitializeImpl())
			{
				// Error: Invalid factory initialization
			}
		}
	}
}

////////////////////////////////////////////////////////////
/// Destroy a factory from memory
////////////////////////////////////////////////////////////
void EntityFactoryDestroy(struct EntityFactoryType * EntityFactory)
{
	if (EntityFactory)
	{
		// Destroy factory impl
		if (EntityFactory->DestroyImpl)
		{
			EntityFactory->DestroyImpl();
		}

		// Destroy entity pool
		if (EntityFactory->EntityPool)
		{
			SetDestroy(EntityFactory->EntityPool);
		}

		// Destroy entity free ids list
		if (EntityFactory->EntityFreeIds)
		{
			ListDestroy(EntityFactory->EntityFreeIds);
		}

		// Destroy map (assume vectors are already deleted)
		if (EntityFactory->ComponentMap)
		{
			HashMapDestroy(EntityFactory->ComponentMap);
		}
	}
}

////////////////////////////////////////////////////////////
/// Create a component vector into a factory
////////////////////////////////////////////////////////////
bool EntityFactoryCreateComponents(struct EntityFactoryType * EntityFactory, uint32 DataType, uint32 DerivedSize)
{
	if (EntityFactory && EntityFactory->ComponentMap)
	{
		// Check if vector component already exists
		struct ComponentPoolType * ComponentPool = (struct ComponentPoolType *)HashMapGet(EntityFactory->ComponentMap, (void *)DataType);

		// Create if not exists
		if (ComponentPool == NULL)
		{
			// Create the component
			ComponentPool = (struct ComponentPoolType *)MemoryAllocate(sizeof(struct ComponentPoolType));

			if (ComponentPool)
			{
				// Allocate vector with component + derived data size
				ComponentPool->Components = VectorNew(ComponentGetSize(DataType, DerivedSize));

				// Allocate vector for the index table
				ComponentPool->Table = VectorNew(sizeof(ComponentIdType));

				// Allocate list for the free ids in the index table (static ones)
				ComponentPool->FreeIds = ListNew(sizeof(ComponentIdType));

				// If valid allocation
				if (ComponentPool->Components && ComponentPool->Table && ComponentPool->FreeIds)
				{
					// Insert into the map if successful
					HashMapInsert(EntityFactory->ComponentMap, (void *)DataType, (void *)ComponentPool);

					return true;
				}
				else
				{
					// Clear components
					VectorDestroy(ComponentPool->Components);

					// Clear index table
					VectorDestroy(ComponentPool->Table);

					// Clear free id list
					ListDestroy(ComponentPool->FreeIds);

					// Clear the pool
					MemoryDeallocate(ComponentPool);
				}
			}
		}
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Link entity component map to each factory components
////////////////////////////////////////////////////////////
void EntityFactoryBindComponents(struct EntityFactoryType * EntityFactory, struct EntityType * Entity)
{
	uinteger DataType;

	for (DataType = 0; DataType < COMPONENT_DATA_SIZE; ++DataType)
	{
		if (EntityFactoryComponentDataGet(EntityFactory->ComponentDataMask, DataType))
		{
			// Create component
			ComponentIdType ComponentId = EntityCreateComponent(Entity, DataType);

			// ...

		}
	}


}

////////////////////////////////////////////////////////////
/// Get component from entity factory
////////////////////////////////////////////////////////////
struct ComponentType * EntityFactoryGetComponent(struct EntityFactoryType * EntityFactory, uint32 DataType, ComponentIdType ComponentId)
{
	if (EntityFactory && ComponentId != COMPONENT_ID_INVALID)
	{
		// Get pool of desired data type
		struct ComponentPoolType * ComponentPool = (struct ComponentPoolType *)HashMapGet(EntityFactory->ComponentMap, (void *)DataType);

		if (ComponentPool)
		{
			// Get dynamic id refering to component vector id
			ComponentIdType * DynamicComponentId = (ComponentIdType *)VectorAt(ComponentPool->Table, ComponentId);

			// Get the component
			return (struct ComponentType *)VectorAt(ComponentPool->Components, *DynamicComponentId);
		}
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy component vector from a factory
////////////////////////////////////////////////////////////
void EntityFactoryDestroyComponents(struct EntityFactoryType * EntityFactory, uint32 DataType)
{
	if (EntityFactory && EntityFactory->ComponentMap)
	{
		// Get component pool
		struct ComponentPoolType * ComponentPool = (struct ComponentPoolType *)HashMapGet(EntityFactory->ComponentMap, (void *)DataType);

		if (ComponentPool)
		{
			// Clear components
			VectorDestroy(ComponentPool->Components);

			// Clear index table
			VectorDestroy(ComponentPool->Table);

			// Clear free id list
			ListDestroy(ComponentPool->FreeIds);

			// Clear the pool
			MemoryDeallocate(ComponentPool);
		}
	}
}

////////////////////////////////////////////////////////////
/// Create an entity in a factory
////////////////////////////////////////////////////////////
struct EntityType * EntityFactoryCreateEntity(struct EntityFactoryType * EntityFactory)
{
	struct EntityType EmptyEntity;

	if (EntityFactory && EntityFactory->EntityPool && EntityFactory->EntityFreeIds)
	{
		bool ClearFreeId;

		// Set to null the entity values and find a free index
		EmptyEntity.Factory = NULL;
		EmptyEntity.Components = NULL;

		// Get free entry
		if (!ListEmpty(EntityFactory->EntityFreeIds))
		{
			// Get first free entry in the set
			EmptyEntity.Index = (EntityIdType)ListFront(EntityFactory->EntityFreeIds);

			// Set clear flag
			ClearFreeId = true;
		}
		else
		{
			// Get index from new entry in the set
			EmptyEntity.Index = (EntityIdType)SetGetSize(EntityFactory->EntityPool);

			// Set clear flag
			ClearFreeId = false;
		}

		// Insert new entity
		if (SetInsert(EntityFactory->EntityPool, (void *)&EmptyEntity))
		{
			struct EntityType * Entity;

			if (ClearFreeId)
			{
				// Clear the free id from list
				ListPopFront(EntityFactory->EntityFreeIds);
			}

			// Link entity to the factory
			Entity = SetGetValueByHash(EntityFactory->EntityPool, EmptyEntity.Index);

			if (Entity != NULL)
			{
				Entity->Factory = EntityFactory;

				return Entity;
			}
		}
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy an entity from a factory
////////////////////////////////////////////////////////////
bool EntityFactoryDestroyEntity(struct EntityType * Entity)
{
	if (Entity && Entity->Factory)
	{
		EntityIdType EntityId = Entity->Index;

		struct HashMapIterator ComponentsIterator;

		// Remove components of the entity from factory
		if (HashMapIteratorBegin(&ComponentsIterator, Entity->Components))
		{
			do
			{
				uint32 DataType = (uint32)HashMapIteratorKey(&ComponentsIterator);

				ComponentIdType ComponentId = (ComponentIdType)HashMapIteratorData(&ComponentsIterator);

				// Remove component
				if (!EntityDestroyComponent(Entity, DataType, ComponentId))
				{
					// Error: Invalid component
					return false;
				}
			} while (!HashMapIteratorEnd(&ComponentsIterator) && HashMapIteratorNext(&ComponentsIterator));
		}

		// Remove entity by its hash from the pool
		SetRemoveByHash(Entity->Factory->EntityPool, EntityGetHash(Entity));

		// Append to free ids list the current removed entity id
		ListPushBack(Entity->Factory->EntityFreeIds, (void *)&EntityId);

		return true;
	}

	// Error: Invalid entity or entity factory
	return false;
}

////////////////////////////////////////////////////////////
/// Create an entity
////////////////////////////////////////////////////////////
EntityIdType EntityCreate(uinteger Type)
{
	if (Type < ENTITY_TYPE_COUNT && EntityFactoryList[Type]() != NULL)
	{
		struct EntityType * Entity = EntityFactoryCreateEntity(EntityFactoryList[Type]());

		if (Entity)
		{
			Entity->Components = HashMapCreate();

            if (Entity->Components)
            {
                EntityFactoryBindComponents(EntityFactoryList[Type](), Entity);

                Entity = Entity->Factory->Create(Entity);

                return Entity->Index;
            }
		}
	}

	return ENTITY_INDEX_INVALID;
}

////////////////////////////////////////////////////////////
/// Get entity from factory
////////////////////////////////////////////////////////////
struct EntityType * EntityGet(uinteger Type, EntityIdType EntityId)
{
	if (Type < ENTITY_TYPE_COUNT && EntityFactoryList[Type]() != NULL)
	{
		struct EntityType * Entity = SetGetValueByHash(EntityFactoryList[Type]()->EntityPool, EntityId);

		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy an entity
////////////////////////////////////////////////////////////
void EntityDestroy(uinteger Type, EntityIdType EntityId)
{
	struct EntityType * Entity = EntityGet(Type, EntityId);

	if (Entity)
	{
		if (Entity->Factory)
		{
			Entity->Factory->Destroy(Entity);
		}

		HashMapDestroy(Entity->Components);

		if (Entity->Factory)
		{
			if (!EntityFactoryDestroyEntity(Entity))
			{
				// Error: Invalid destruction
			}
		}
		else
		{
			MemoryDeallocate(Entity);
		}
	}
}

////////////////////////////////////////////////////////////
/// Creates a component in the factory
////////////////////////////////////////////////////////////
ComponentIdType EntityCreateComponent(struct EntityType * Entity, uint32 DataType)
{
	ComponentIdType ComponentId = COMPONENT_ID_INVALID;

	if (Entity->Factory)
	{
		// Get pool of desired data type
		struct ComponentPoolType * ComponentPool = (struct ComponentPoolType *)HashMapGet(Entity->Factory->ComponentMap, (void *)DataType);

		if (ComponentPool)
		{
			bool ClearFreeId;

			// Check if there are free ids
			if (!ListEmpty(ComponentPool->FreeIds))
			{
				// Get first free entry in the set
				ComponentId = (ComponentIdType)ListFront(ComponentPool->FreeIds);

				// Set clear flag
				ClearFreeId = true;
			}
			else
			{
				// Get index from new entry in the set
				ComponentId = (ComponentIdType)VectorSize(ComponentPool->Table);

				// Reserve a slot in the table
				VectorPushBackEmpty(ComponentPool->Table);

				// Set clear flag
				ClearFreeId = false;
			}

			if (ComponentId != COMPONENT_ID_INVALID)
			{
				struct ComponentType * Component;

				// Get dynamic id referring to component vector id
				ComponentIdType * DynamicComponentId = (ComponentIdType *)VectorAt(ComponentPool->Table, ComponentId);

				// Insert the new component in the pool and update its dynamic id reference
				*DynamicComponentId = VectorSize(ComponentPool->Components);

				// Push the new component in the vector
				VectorPushBackEmpty(ComponentPool->Components);

				// Get the component
				Component = (struct ComponentType *)VectorBack(ComponentPool->Components);

				// Auto-reference with the static id
				Component->Index = ComponentId;

				// Link data to component data type holder
				Component->DataImpl.Type = DataType;
				Component->DataImpl.Size = VectorTypeSize(ComponentPool->Components);

				// Set attributes to null because pointer will be recalculated each time
				Component->DataImpl.Attributes = NULL; //ComponentGetDataImpl(Component);

				// Link data type to component and component to entity
				Component = ComponentInitialize(Component, Entity, &Component->DataImpl, NULL);

				// If successful creation
				if (Component)
				{
					if (ClearFreeId)
					{
						// Clear index from free list
						ListPopFront(ComponentPool->FreeIds);
					}

					// Return static reference (to table)
					return Component->Index;
				}
			}
		}
	}

	return COMPONENT_ID_INVALID;
}

////////////////////////////////////////////////////////////
/// Destroy a component of the factory
////////////////////////////////////////////////////////////
bool EntityDestroyComponent(struct EntityType * Entity, uint32 DataType, ComponentIdType ComponentId)
{
	if (Entity->Factory)
	{
		// Get pool of desired data type
		struct ComponentPoolType * ComponentPool = (struct ComponentPoolType *)HashMapGet(Entity->Factory->ComponentMap, (void *)DataType);

		if (ComponentPool)
		{
			struct ComponentType * Component = EntityFactoryGetComponent(Entity->Factory, DataType, ComponentId);

			if (Component)
			{
				// Get dynamic id refering to component vector id
				ComponentIdType * DynamicComponentId = (ComponentIdType *)VectorAt(ComponentPool->Table, ComponentId);

				// Delete component
				ComponentDestroy(Component);

				if (DynamicComponentId && *DynamicComponentId != COMPONENT_ID_INVALID)
				{
					uinteger Id;

					// Remove from component pool
					VectorErase(ComponentPool->Components, *DynamicComponentId);

					// Reindex table of dynamic ids
					for (Id = *DynamicComponentId; Id < VectorSize(ComponentPool->Components); ++Id)
					{
						struct ComponentType * Component = (struct ComponentType *)VectorAt(ComponentPool->Components, Id);

						ComponentIdType * Iterator = (ComponentIdType *)VectorAt(ComponentPool->Table, Component->Index);

						*Iterator = Id;
					}

					// Insert static id into free id list
					ListPushBack(ComponentPool->FreeIds, (void *)ComponentId);

					// Set component id to invalid
					*DynamicComponentId = COMPONENT_ID_INVALID;
				}
			}


		}
	}

	// Invalid component
	return false;
}

////////////////////////////////////////////////////////////
/// Attach component to an entity
////////////////////////////////////////////////////////////
void EntityAttachComponent(struct EntityType * Entity, struct ComponentType * Component)
{
	if (Entity && Component)
	{
		// Set entity reference
		Component->EntityId = Entity->Index;

		// Set entity factory reference
		Component->EntityFactory = Entity->Factory->Type;

		if (Component->Managed)
		{
			// Append to component map
			HashMapInsert(Entity->Components, (void *)Component->DataImpl.Type, (void *)Component->Index);
		}
		else
		{
			// Append to map the pointer directly
			HashMapInsert(Entity->Components, (void *)Component->DataImpl.Type, (void *)Component);
		}
	}
}

////////////////////////////////////////////////////////////
/// Detach component to an entity
////////////////////////////////////////////////////////////
void EntityDetachComponent(struct EntityType * Entity, struct ComponentType * Component)
{
    if (Entity && Component->EntityId != ENTITY_INDEX_INVALID &&
        Entity->Index == Component->EntityId &&
        Entity->Factory && Entity->Factory->Type == Component->EntityFactory)
    {
		// Remove from component map
		HashMapRemove(Entity->Components, (void *)Component->DataImpl.Type);

		// Set entity reference
		Component->EntityId = ENTITY_INDEX_INVALID;

		// Set entity factory reference
        Component->EntityFactory = ENTITY_TYPE_INVALID;
	}
}
