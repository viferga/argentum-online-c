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
#include <Scene/EntityManager.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Creates an entity list
////////////////////////////////////////////////////////////
struct EntityList * EntityManagerCreate()
{
	struct EntityList * List = (struct EntityList*)(MemoryAllocate(sizeof(struct EntityList)));

	if (List)
	{
		EntityManagerReset(List);
		return List;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Reset an entity list
////////////////////////////////////////////////////////////
void EntityManagerReset(struct EntityList * List)
{
	List->First = List->Last = NULL;
	List->Size = 0;
}

////////////////////////////////////////////////////////////
/// Release all nodes of entity list
////////////////////////////////////////////////////////////
void EntityManagerRelease(struct EntityList * List, bool Remove)
{
	struct EntityNode * Iterator = List->First;

	while (Iterator != NULL)
	{
		struct EntityNode * Next = Iterator->Next;

		if (Remove)
		{
			EntityDestroy(Iterator->Data);
		}

		MemoryDeallocate(Iterator);

		Iterator = Next;
	}
}

////////////////////////////////////////////////////////////
/// Clears an entity list
////////////////////////////////////////////////////////////
void EntityManagerClear(struct EntityList * List)
{
	EntityManagerRelease(List, false);
	EntityManagerReset(List);
	List = NULL;
}

////////////////////////////////////////////////////////////
/// Destroy an entity list
////////////////////////////////////////////////////////////
void EntityManagerDestroy(struct EntityList * List)
{
	EntityManagerRelease(List, true);
	MemoryDeallocate(List);
}

////////////////////////////////////////////////////////////
/// Insert an entity into a list
////////////////////////////////////////////////////////////
void EntityManagerInsert(struct EntityList * List, struct EntityType * Entity)
{
	struct EntityNode * Node = (struct EntityNode*)(MemoryAllocate(sizeof(struct EntityNode)));

	Node->Data = Entity;
	Node->Next = NULL;

	if (List->First == NULL)
	{
		List->First = List->Last = Node;
	}
	else
	{
		List->Last->Next = Node;
		List->Last = Node;
	}

	List->Size++;
}

////////////////////////////////////////////////////////////
/// Remove an entity from a list
////////////////////////////////////////////////////////////
void EntityManagerRemove(struct EntityList * List, struct EntityType * Entity)
{
	struct EntityNode * Iterator = List->First;
	struct EntityNode * Previous = NULL;

	while (Iterator != NULL)
	{
		if (Iterator->Data == Entity)
		{
			if (Previous == NULL)
			{
				List->First = Iterator->Next;
			}
			else if (Iterator->Next == NULL)
			{
				List->Last = Previous;
				List->Last->Next = NULL;
			}
			else
			{
				Previous->Next = Iterator->Next;
			}

			List->Size--;

			Iterator->Data = NULL;
			Iterator->Next = NULL;

			MemoryDeallocate(Iterator);

			return;
		}

		Previous = Iterator;
		Iterator = Iterator->Next;
	}
}

////////////////////////////////////////////////////////////
/// Check if an entity exists in a list
////////////////////////////////////////////////////////////
bool EntityManagerExists(struct EntityList * List, struct EntityType * Entity)
{
	struct EntityNode * Iterator = List->First;

	while (Iterator != NULL)
	{
		if (Iterator->Data == Entity)
			return true;

		Iterator = Iterator->Next;
	}

	return false;
}
