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
#include <World/Octree.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create an octree structure
////////////////////////////////////////////////////////////
struct OctreeType * OctreeCreate()
{
	struct OctreeType * Octree = (struct OctreeType*)MemoryAllocate(sizeof(struct OctreeType));

	if (Octree)
	{
		Octree->Box = BoundingBoxCreate();

		if (!Octree->Box)
		{
			OctreeDestroy(Octree);
			return NULL;
		}

		Octree->List = NULL;

		return OctreeReset(Octree);
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Initialize an octree specifieng it's properties
////////////////////////////////////////////////////////////
struct OctreeType * OctreeInitialize(struct OctreeType * Octree, struct OctreeType * Parent,
									 struct BoundingBox * Box, uint32 Depth, uint32 Type)
{
	BoundingBoxCopy(Octree->Box, Box);

	Octree->Parent = Parent;
	Octree->Depth = Depth;
	Octree->Type = Type;

	if (Type == OCTREE_NODE_TYPE_LEAF || Type == OCTREE_NODE_TYPE_ROOT)
	{
		if (!Octree->List)
		{
			Octree->List = EntityManagerCreate();

			if (!Octree->List)
			{
				OctreeDestroy(Octree);
				return NULL;
			}
		}

		EntityManagerReset(Octree->List);
	}

	return Octree;
}

////////////////////////////////////////////////////////////
/// Reset the octree
////////////////////////////////////////////////////////////
struct OctreeType * OctreeReset(struct OctreeType * Octree)
{
	uint32 i;

	for (i = 0; i < 8; i++)
	{
		Octree->Child[i] = NULL;
	}

	Octree->Type = OCTREE_NODE_TYPE_NULL;
	Octree->Depth = 0;
	Octree->Parent = NULL;
	BoundingBoxSetNull(Octree->Box);
	
	if (Octree->List != NULL)
	{
		EntityManagerReset(Octree->List);
	}

	return Octree;
}

////////////////////////////////////////////////////////////
/// Destroy octree structure
////////////////////////////////////////////////////////////
void OctreeDestroy(struct OctreeType * Octree)
{
	if (OctreeHasChildren(Octree))
	{
		uint32 i;

		for (i = 0; i < 8; i++)
		{
			OctreeDestroy(Octree->Child[i]);
		}
	}

	BoundingBoxDestroy(Octree->Box);

	if (Octree->List)
	{
		EntityManagerDestroy(Octree->List);
	}

	Deallocate(Octree);
}

////////////////////////////////////////////////////////////
/// Update entities contained in the octree
////////////////////////////////////////////////////////////
void OctreeUpdate(struct OctreeType * Octree, float ElapsedTime)
{
	if (Octree->Type != OCTREE_NODE_TYPE_LEAF && Octree->Type != OCTREE_NODE_TYPE_NULL)
	{
		uint32 i;

		for (i = 0; i < 8; i++)
		{
			if (Octree->Child[i])
			{
				OctreeUpdate(Octree->Child[i], ElapsedTime);
			}
		}
	}

	// Render entities
	if (Octree->List)
	{
		struct EntityNode * Iterator = Octree->List->First;

		while (Iterator != NULL)
		{
			// No restriction here
			EntityUpdate(Iterator->Data, ElapsedTime);
			Iterator = Iterator->Next;
		}
	}
}

////////////////////////////////////////////////////////////
/// Check if octree node has children nodes
////////////////////////////////////////////////////////////
bool OctreeHasChildren(struct OctreeType * Octree)
{
	return (bool)(Octree &&
				 (Octree->Type != OCTREE_NODE_TYPE_NULL) &&
				 (Octree->Type == OCTREE_NODE_TYPE_NODE ||
				 (Octree->Type == OCTREE_NODE_TYPE_ROOT && Octree->Child[0] != NULL)));
}

////////////////////////////////////////////////////////////
/// Moves all entities into its children
////////////////////////////////////////////////////////////
void OctreeSpawnEntity(struct OctreeType * Octree)
{
	if (OctreeHasChildren(Octree) && Octree->List && Octree->List->Size > 0)
	{
		struct EntityNode * Iterator = Octree->List->First;

		while (Iterator != NULL)
		{
			uint32 i;

			for (i = 0; i < 8; i++)
			{
				// (INSIDE || OVERLAP) : Improve precision
				if (BoundingBoxCollision(Octree->Child[i]->Box, Iterator->Data->Box))
				{
					EntityManagerInsert(Octree->Child[i]->List, Iterator->Data);
					break;
				}
			}
			
			Iterator = Iterator->Next;
		}

		EntityManagerClear(Octree->List);
	}
}

////////////////////////////////////////////////////////////
/// Collect all entities of an octree
////////////////////////////////////////////////////////////
void OctreeCollectEntity(struct OctreeType * Octree, struct EntityList * List)
{
	if (Octree && List)
	{
		if (OctreeHasChildren(Octree))
		{
			uint32 i;

			for (i = 0; i < 8; i++)
			{
				OctreeCollectEntity(Octree->Child[i], List);
			}
		}
		else
		{
			if (Octree->List && Octree->List->Size > 0)
			{
				struct EntityNode * Iterator = Octree->List->First;

				while (Iterator != NULL)
				{
					EntityManagerInsert(List, Iterator->Data);
					Iterator = Iterator->Next;
				}

				EntityManagerClear(Octree->List);
			}
		}
	}
}

////////////////////////////////////////////////////////////
/// Create new children in an octree
////////////////////////////////////////////////////////////
void OctreeCreateChildren(struct OctreeType * Octree)
{
	if (!OctreeHasChildren(Octree))
	{
		struct BoundingBox ChildBox;
		struct Vector3f ChildCenter;
		float HalfRadius = (float)BoundingBoxAxisDistance(Octree->Box, 0) * 0.5f;
		uint32 i;

		for (i = 0; i < 8; i++)
		{
			Vector3fSet(&ChildCenter,
						(i & OCTREE_X_BIT) ? Octree->Box->Center.x - HalfRadius : Octree->Box->Center.x + HalfRadius,
						(i & OCTREE_Y_BIT) ? Octree->Box->Center.y - HalfRadius : Octree->Box->Center.y + HalfRadius,
						(i & OCTREE_Z_BIT) ? Octree->Box->Center.z - HalfRadius : Octree->Box->Center.z + HalfRadius);

			BoundingBoxSetRadius(&ChildBox, &ChildCenter, HalfRadius);

			Octree->Child[i] = OctreeInitialize(OctreeCreate(), Octree,
												&ChildBox, (Octree->Depth + 1),
												OCTREE_NODE_TYPE_LEAF);
		}

		if (Octree->Type != OCTREE_NODE_TYPE_ROOT)
		{
			Octree->Type = OCTREE_NODE_TYPE_NODE;
		}

		// Spawn entity list to child nodes
		OctreeSpawnEntity(Octree);
	}
}

////////////////////////////////////////////////////////////
/// Destroy recursively all children of an octree
////////////////////////////////////////////////////////////
void OctreeDestroyChildren(struct OctreeType * Octree)
{
	if (OctreeHasChildren(Octree))
	{
		uint32 i;

		if (!Octree->List)
		{
			Octree->List = EntityManagerCreate();
		}

		OctreeCollectEntity(Octree, Octree->List);

		for (i = 0; i < 8; i++)
		{
			OctreeDestroyChildren(Octree->Child[i]);
			OctreeDestroy(Octree->Child[i]);
		}

		if (Octree->Type != OCTREE_NODE_TYPE_ROOT)
		{
			Octree->Type = OCTREE_NODE_TYPE_LEAF;
		}
	}
}

////////////////////////////////////////////////////////////
/// Add entity into an octree
////////////////////////////////////////////////////////////
void OctreeAddEntity(struct OctreeType * Octree, struct EntityType * Entity)
{
	if (!OctreeHasChildren(Octree) &&
		 Octree->Depth < OCTREE_MAX_DEPTH &&
		 Octree->List->Size > OCTREE_MAX_ENTITY_SIZE)
	{
		OctreeCreateChildren(Octree);
	}

	if (OctreeHasChildren(Octree))
	{
		uint32 i;

		for (i = 0; i < 8; i++)
		{
			// (INSIDE || OVERLAP) : Improve precision
			if (BoundingBoxCollision(Octree->Child[i]->Box, Entity->Box))
			{
				OctreeAddEntity(Octree->Child[i], Entity);
				break;
			}
		}
	}
	else
	{
		// Add entity
		EntityManagerInsert(Octree->List, Entity);
	}
}

////////////////////////////////////////////////////////////
/// Remove entity from an octree
////////////////////////////////////////////////////////////
void OctreeRemoveEntity(struct OctreeType * Octree, struct EntityType * Entity)
{
	// todo: debug
	if (Octree->Type == OCTREE_NODE_TYPE_LEAF)
	{
		EntityManagerRemove(&Octree->List, Entity);

		if (Octree->List.Size <= OCTREE_MIN_ENTITY_SIZE)
		{
			OctreeCollectEntity(Octree, &Octree->Parent->List);

			OctreeDestroy(Octree);
		}
	}
	else
	{
		uint32 i;

		for (i = 0; i < 8; i++)
		{
			if (BoundingBoxCollisionCube(Entity->Box, &Octree->Child[i]->Center, Octree->Child[i]->Radius))
			{
				OctreeRemoveEntity(Octree->Child[i], Entity);
				return;
			}
		}
	}
}

////////////////////////////////////////////////////////////
/// Get potential collisions related to entity in octree
////////////////////////////////////////////////////////////
void OctreeGetPotentialCollisions(struct OctreeType * Octree, List EntityRefList, struct EntityType * Entity)
{
	// todo: debug
	if (Octree && List && Entity)
	{
		if (BoundingBoxCollisionCube(Entity->Box, &Octree->Center, Octree->Radius))
		{
			if (Octree->Type == OCTREE_NODE_TYPE_NODE)
			{
				uint32 i;

				for (i = 0; i < 8; i++)
				{
					OctreeGetPotentialCollisions(Octree->Child[i], List, Entity);
				}
			}

			if (List && Octree->List.Size > 0)
			{
				struct EntityNode * Iterator = Octree->List.First;

				while (Iterator != NULL)
				{
					EntityManagerInsert(List, Iterator->Data);
					Iterator = Iterator->Next;
				}
			}
		}
	}
}
