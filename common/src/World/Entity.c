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
static struct EntityImplFactoryType
	EntityFactoryList[ENTITY_TYPE_COUNT] = {
		{ TypeInit(Create, /*&EntityTerrainCreate*/ NULL),	TypeInit(Destroy, /*&EntityTerrainDestroy*/ NULL) },
		{ TypeInit(Create, /*&EntityTriggerCreate*/ NULL),	TypeInit(Destroy, /*&EntityTriggerDestroy*/ NULL) },
		{ TypeInit(Create, /*&EntityLightCreate*/ NULL),	TypeInit(Destroy, /*&EntityLightDestroy*/ NULL) },
		{ TypeInit(Create, /*&EntityModelCreate*/ NULL),	TypeInit(Destroy, /*&EntityModelDestroy*/ NULL) },
		{ TypeInit(Create, /*&EntityParticleCreate*/ NULL),	TypeInit(Destroy, /*&EntityParticleDestroy*/ NULL) },
		{ TypeInit(Create, /*&EntityPointCreate*/ NULL),	TypeInit(Destroy, /*&EntityPointDestroy*/ NULL) }
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create an entity
////////////////////////////////////////////////////////////
struct EntityType * EntityCreate(uint32 Index, uint32 Type)
{
	if (Type < ENTITY_TYPE_COUNT)
	{
		struct EntityType * Entity = (struct EntityType*)MemoryAllocate(sizeof(struct EntityType));

		if (Entity)
		{
			Entity->Index			= Index;

			Entity->Components		= HashMapCreate();
			Entity->DataType		= BitSetCreate(COMPONENT_DATA_SIZE);

			Entity->Impl.Type		= Type;
			Entity->Impl.Factory	= &EntityFactoryList[Type];

			if (Entity->Impl.Factory)
			{
				if (Entity->Impl.Factory->Create(Entity))
				{
					return Entity;
				}
			}

			MemoryDeallocate(Entity);

			return NULL;
		}
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy an entity
////////////////////////////////////////////////////////////
void EntityDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		if (Entity->Impl.Factory)
		{
			Entity->Impl.Factory->Destroy(Entity);
		}

		HashMapDestroy(Entity->Components);

		BitSetDestroy(Entity->DataType);

		MemoryDeallocate(Entity);
	}
}

////////////////////////////////////////////////////////////
/// Attach component to an entity
////////////////////////////////////////////////////////////
void EntityAttachComponent(struct EntityType * Entity, struct ComponentType * Component)
{
	// Set entity reference
	Component->Entity = Entity;

	// Append to component map
	HashMapInsert(Entity->Components, (void *)Component->DataType, Component->Data);

	// Set bitset flag
	// Entity->DataType
}

////////////////////////////////////////////////////////////
/// Detach component to an entity
////////////////////////////////////////////////////////////
void EntityDetachComponent(struct EntityType * Entity, struct ComponentType * Component)
{
	// Set bitset flag
	// Entity->DataType

	if (Component->Entity)
	{
		// Remove from component map
		HashMapRemove(Entity->Components, (void *)Component->DataType);

		// Set entity reference
		Component->Entity = NULL;
	}

	// Set data reference (data deallocation must be managed)
	Component->Data = NULL;

	// Set impl reference
	Component->Impl = NULL;

	// Set tag reference
	Component->Tag = NULL;
}