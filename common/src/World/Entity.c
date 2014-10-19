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

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////

// todo: move to respective modules and implement it

struct EntityFactoryType EntityTerrainFactory = {
	ENTITY_TYPE_TERRAIN,
	TypeInit(Create, /*&EntityTerrainCreate*/ NULL),
	TypeInit(Destroy, /*&EntityTerrainDestroy*/ NULL),
	NULL,
	NULL
};

struct EntityFactoryType EntityTriggerFactory = {
	ENTITY_TYPE_TRIGGER,
	TypeInit(Create, /*&EntityTriggerCreate*/ NULL),
	TypeInit(Create, /*&EntityTriggerDestroy*/ NULL),
	NULL,
	NULL
};

struct EntityFactoryType EntityLightFactory = {
	ENTITY_TYPE_LIGHT,
	TypeInit(Create, /*&EntityLightCreate*/ NULL),
	TypeInit(Destroy, /*&EntityLightDestroy*/ NULL),
	NULL,
	NULL
};

struct EntityFactoryType EntityModelFactory = {
	ENTITY_TYPE_MODEL,
	TypeInit(Create, /*&EntityModelCreate*/ NULL),
	TypeInit(Destroy, /*&EntityModelDestroy*/ NULL),
	NULL,
	NULL
};

struct EntityFactoryType EntityParticleFactory = {
	ENTITY_TYPE_PARTICLE,
	TypeInit(Create, /*&EntityParticleCreate*/ NULL),
	TypeInit(Destroy, /*&EntityParticleDestroy*/ NULL),
	NULL,
	NULL
};

struct EntityFactoryType *
	EntityFactoryList[ENTITY_TYPE_COUNT] = {
		&EntityTerrainFactory,
		&EntityTriggerFactory,
		&EntityLightFactory,
		&EntityModelFactory,
		&EntityParticleFactory,
		&EntityPointFactory
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize all factories
////////////////////////////////////////////////////////////
void EntitySystemInitialize()
{
	uinteger i;

	for (i = 0; i < ENTITY_TYPE_COUNT; ++i)
	{
		EntityFactoryInitialize(EntityFactoryList[i]);
	}
}

////////////////////////////////////////////////////////////
/// Destroy all factories
////////////////////////////////////////////////////////////
void EntitySystemDestroy()
{
	uinteger i;

	for (i = 0; i < ENTITY_TYPE_COUNT; ++i)
	{
		EntityFactoryDestroy(EntityFactoryList[i]);
	}
}

////////////////////////////////////////////////////////////
/// Initialize a factory
////////////////////////////////////////////////////////////
void EntityFactoryInitialize(struct EntityFactoryType * EntityFactory)
{
	if (EntityFactory)
	{
		if (EntityFactory->EntityList == NULL)
		{
			EntityFactory->EntityList = VectorNew(sizeof(struct EntityType));
		}

		if (EntityFactory->ComponentMap == NULL)
		{
			EntityFactory->ComponentMap = HashMapCreate();
		}

		if (!EntityFactory->InitializeImpl())
		{
			// Error: Invalid factory initialization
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
		EntityFactory->DestroyImpl();

		// Destroy entity list
		if (EntityFactory->EntityList)
		{
			VectorDestroy(EntityFactory->EntityList);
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
		Vector Components = (Vector)HashMapGet(EntityFactory->ComponentMap, (void *)DataType);

		if (Components == NULL)
		{
			Components = VectorNew(ComponentGetSize(DataType, DerivedSize));

			if (Components)
			{
				HashMapInsert(EntityFactory->ComponentMap, (void *)DataType, (void *)Components);
			}
		}

		return (Components != NULL);
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Destroy component vector from a factory
////////////////////////////////////////////////////////////
void EntityFactoryDestroyComponents(struct EntityFactoryType * EntityFactory, uint32 DataType)
{
	if (EntityFactory && EntityFactory->ComponentMap)
	{
		Vector Components = (Vector)HashMapGet(EntityFactory->ComponentMap, (void *)DataType);

		if (Components != NULL)
		{
			VectorDestroy(Components);
		}
	}
}

////////////////////////////////////////////////////////////
/// Create an entity in a factory
////////////////////////////////////////////////////////////
struct EntityType * EntityFactoryCreateEntity(struct EntityFactoryType * EntityFactory)
{
	if (EntityFactory)
	{
		struct EntityType * Entity;

		VectorPushBackEmpty(EntityFactory->EntityList);

		Entity = (struct EntityType *)VectorBack(EntityFactory->EntityList);

		if (Entity != NULL)
		{
			Entity->Factory = EntityFactory;

			return Entity;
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
		uinteger i;

		// Find entity on the factory list
		for (i = 0; i < VectorSize(Entity->Factory->EntityList); ++i)
		{
			struct EntityType * EntityIterator = VectorAt(Entity->Factory->EntityList, i);

			// Entity found
			if (EntityIterator->Index == Entity->Index)
			{
				struct HashMapIterator ComponentsIterator;

				// Remove components of the entity from factory
				if (HashMapIteratorBegin(&ComponentsIterator, Entity->Components))
				{
					do
					{
						struct ComponentType * Component =
							(struct ComponentType *)HashMapIteratorData(&ComponentsIterator);

						// Remove component
						if (Component)
						{
							if (!EntityDestroyComponent(Entity, Component))
							{
								// Error: Invalid component
								return false;
							}
						}

					} while (!HashMapIteratorEnd(&ComponentsIterator) && HashMapIteratorNext(&ComponentsIterator));
				}

				// Remove entity from factory
				VectorErase(Entity->Factory->EntityList, i);

				return true;
			}
		}
	}

	// Error: Invalid entity or entity factory
	return false;
}

////////////////////////////////////////////////////////////
/// Create an entity
////////////////////////////////////////////////////////////
struct EntityType * EntityCreate(uint32 Index, uint32 Type)
{
	struct EntityType * Entity = NULL;
	
	if (Type < ENTITY_TYPE_COUNT && EntityFactoryList[Type] != NULL)
	{
		Entity = EntityFactoryCreateEntity(EntityFactoryList[Type]);

		if (Entity)
		{
			Entity->Index		= Index;

			Entity->Components	= HashMapCreate();

			Entity->DataType	= BitSetCreate(COMPONENT_DATA_SIZE);

			Entity				= Entity->Factory->Create(Entity);
		}
		else
		{
			return NULL;
		}
	}
	else
	{
		Entity = (struct EntityType*)MemoryAllocate(sizeof(struct EntityType));

		if (Entity)
		{
			Entity->Index		= Index;

			Entity->Components	= HashMapCreate();

			Entity->DataType	= BitSetCreate(COMPONENT_DATA_SIZE);

			Entity->Factory		= NULL;
		}
		else
		{
			return NULL;
		}
	}

	return Entity;
}

////////////////////////////////////////////////////////////
/// Destroy an entity
////////////////////////////////////////////////////////////
void EntityDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		if (Entity->Factory)
		{
			Entity->Factory->Destroy(Entity);
		}

		HashMapDestroy(Entity->Components);

		BitSetDestroy(Entity->DataType);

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
struct ComponentType * EntityCreateComponent(struct EntityType * Entity, uint32 DataType)
{
	if (Entity->Factory)
	{
		Vector Components = (Vector)HashMapGet(Entity->Factory->ComponentMap, (void *)DataType);
		
		VectorPushBackEmpty(Components);
		
		return (struct ComponentType *)VectorBack(Components);
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy a component of the factory
////////////////////////////////////////////////////////////
bool EntityDestroyComponent(struct EntityType * Entity, struct ComponentType * Component)
{
	if (Entity->Factory)
	{
		// Obtain component vector containing it
		Vector Components = (Vector)HashMapGet(Entity->Factory->ComponentMap, (void *)Component->DataImpl.Type);

		uinteger i;

		for (i = 0; i < VectorSize(Components); ++i)
		{
			if (VectorAt(Components, i) == Component)
			{
				VectorErase(Components, i);

				return true;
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
	// Set entity reference
	Component->Entity = Entity;

	// Append to component map
	HashMapInsert(Entity->Components, (void *)Component->DataImpl.Type, (void *)Component);

	// Set bitset flag
	BitSetAdd(Entity->DataType, Component->DataImpl.Type);
}

////////////////////////////////////////////////////////////
/// Detach component to an entity
////////////////////////////////////////////////////////////
void EntityDetachComponent(struct EntityType * Entity, struct ComponentType * Component)
{
	// Set bitset flag
	BitSetClear(Entity->DataType, Component->DataImpl.Type);

	if (Component->Entity)
	{
		// Remove from component map
		HashMapRemove(Entity->Components, (void *)Component->DataImpl.Type);

		// Set entity reference
		Component->Entity = NULL;
	}
}