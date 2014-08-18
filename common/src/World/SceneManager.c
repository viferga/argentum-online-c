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
#include <System/DataTypes/List.h>
#include <System/DataTypes/Set.h>
#include <Game/Tick.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Member Data
////////////////////////////////////////////////////////////
struct SceneActionEventType
{
	uint32	Index;				//< Index of the entity
	uint8	Movement;			//< Movement user want to do
};

struct SceneActionQueueType
{
	List	Events;				//< List of SceneActionEvents
};

void SceneManagerEventAttach(struct SceneActionQueueType * ActionQueue, uint32 Index, uint8 Movement)
{
	struct SceneActionEventType Action = { Index, Movement };

	ListAppend(ActionQueue->Events, &Action);
}

TickFuncRet SceneActionEventHandler(TickData Data)
{
	struct SceneActionQueueType * ActionQueue = (struct SceneActionQueueType *)Data;

	struct SceneActionEventType * ActionIt;

	struct EntityType * EntityIt;

	List UpdateEntityList;

	// For each queued action
	ListForEach(ActionQueue->Events, ActionIt, struct SceneActionEventType)
	{
		List WitnessList;

		struct EntityType * WitnessIt;

		// Find entity in the octree
		struct EntityType * Entity = EntityManagerGet(ActionIt->Index);

		// Update entity in the scene with specified action
		SceneManagerEntityMove(Entity, Movement, WitnessList);

		// Append entity to each witness
		ListForEach(WitnessList, WitnessIt, struct EntityType)
		{
			// Append to witness the updated entity
			EntityManagerAppendUpdate(WitnessIt, Entity);
		}
	}

	// Get entities need to be updated
	EntityManagerGetUpdateList(UpdateEntityList);

	// For each entity needs update
	ListForEach(UpdateEntityList, EntityIt, struct EntityType)
	{
		// Get user attached to entity (player)
		// EntityIt->Attr...

		// Send world update packet
		// PacketSendWorldUpdate(User);
	}
	
}
