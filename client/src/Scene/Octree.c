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

#include <Scene/Octree.h>
#include <Graphics/Device.h> //todo: remove this
#include <System/Memory/General.h>

void OctreeDebugRender(struct Vector3f * Center, float Radius);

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
struct OctreeType * OctreeInitialize(struct OctreeType * Octree, struct OctreeType * Parent,
									 struct BoundingBox * Box, uint32 Depth, uint32 Type)
{
	BoundingBoxCopy(Octree->Box, Box);

	Octree->Parent = Parent;
	Octree->Depth = Depth;
	Octree->Type = Type;

	if (Type == OCT_NODE_TYPE_LEAF || Type == OCT_NODE_TYPE_ROOT)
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

struct OctreeType * OctreeReset(struct OctreeType * Octree)
{
	uint32 i;

	for (i = 0; i < 8; i++)
	{
		Octree->Child[i] = NULL;
	}

	Octree->Type = OCT_NODE_TYPE_NULL;
	Octree->Depth = 0;
	Octree->Parent = NULL;
	BoundingBoxSetNull(Octree->Box);
	
	if (Octree->List != NULL)
	{
		EntityManagerReset(Octree->List);
	}

	return Octree;
}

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

	MemoryDeallocate(Octree);
}

void OctreeRender(struct OctreeType * Octree, struct CameraType * Camera, bool Debug)
{
	if (FrustumCheckCube(&Camera->Frustum, &Octree->Box->Center, (float)BoundingBoxAxisDistance(Octree->Box, VECTOR_COORD_X)))
	{
		if (Octree->Type != OCT_NODE_TYPE_LEAF && Octree->Type != OCT_NODE_TYPE_NULL)
		{
			uint32 i;

			for (i = 0; i < 8; i++)
			{
				if (Octree->Child[i])
				{
					OctreeRender(Octree->Child[i], Camera, Debug);
				}
			}
		}

		// Render entities
		if (Octree->List)
		{
			struct EntityNode * Iterator = Octree->List->First;

			while (Iterator != NULL)
			{
				if (FrustumCheckBoundingBox(&Camera->Frustum, Iterator->Data->Box, FRUSTUM_INSIDE))
				{
					EntityRender(Iterator->Data);
				}
				Iterator = Iterator->Next;
			}
		}
		

		if (Debug)
		{
			double Distance;

			BoundingBoxLongestAxis(Octree->Box, &Distance);

			if (Octree->List->Size > 0)
			{
				// Render with red color
				glColor3f(1.0f, 0.0f, 0.0f);
			}
			else
			{
				// Render with white color
				glColor3f(1.0f, 1.0f, 1.0f);
			}


			OctreeDebugRender(&Octree->Box->Center, (float)Distance * 0.5f);
		}
	}
}

void OctreeUpdate(struct OctreeType * Octree, float ElapsedTime)
{
	if (Octree->Type != OCT_NODE_TYPE_LEAF && Octree->Type != OCT_NODE_TYPE_NULL)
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

bool OctreeHasChildren(struct OctreeType * Octree)
{
	return (bool)(Octree &&
				 (Octree->Type != OCT_NODE_TYPE_NULL) &&
				 (Octree->Type == OCT_NODE_TYPE_NODE ||
				 (Octree->Type == OCT_NODE_TYPE_ROOT && Octree->Child[0] != NULL)));
}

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
						(i & OCT_X_BIT) ? Octree->Box->Center.x - HalfRadius : Octree->Box->Center.x + HalfRadius,
						(i & OCT_Y_BIT) ? Octree->Box->Center.y - HalfRadius : Octree->Box->Center.y + HalfRadius,
						(i & OCT_Z_BIT) ? Octree->Box->Center.z - HalfRadius : Octree->Box->Center.z + HalfRadius);

			BoundingBoxSetRadius(&ChildBox, &ChildCenter, HalfRadius);

			Octree->Child[i] = OctreeInitialize(OctreeCreate(), Octree,
												&ChildBox, (Octree->Depth + 1),
												OCT_NODE_TYPE_LEAF);
		}

		if (Octree->Type != OCT_NODE_TYPE_ROOT)
		{
			Octree->Type = OCT_NODE_TYPE_NODE;
		}

		// Spawn entity list to child nodes
		OctreeSpawnEntity(Octree);
	}
}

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

		if (Octree->Type != OCT_NODE_TYPE_ROOT)
		{
			Octree->Type = OCT_NODE_TYPE_LEAF;
		}
	}
}

void OctreeAddEntity(struct OctreeType * Octree, struct EntityType * Entity)
{
	if (!OctreeHasChildren(Octree) &&
		 Octree->Depth < OCT_MAX_DEPTH &&
		 Octree->List->Size > OCT_MAX_ENTITY_SIZE)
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

void OctreeRemoveEntity(struct OctreeType * Octree, struct EntityType * Entity)
{
	/*if (Octree->Type == OCT_NODE_TYPE_LEAF)
	{
		EntityManagerRemove(&Octree->List, Entity);

		if (Octree->List.Size <= OCT_MIN_ENTITY_SIZE)
		{
			//OctreeCollectEntity(Octree, &Octree->Parent->List);
			// Remove this node?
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
	}*/
}

void OctreeGetPotentialCollisions(struct OctreeType * Octree, struct EntityList * List, struct EntityType * Entity)
{
	/*if (Octree && List && Entity)
	{
		if (BoundingBoxCollisionCube(Entity->Box, &Octree->Center, Octree->Radius))
		{
			if (Octree->Type == OCT_NODE_TYPE_NODE)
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
	}*/
}

void OctreeDebugRender(struct Vector3f * Center, float Radius)
{
	glLineWidth(2.0f);

    glTranslatef(-Center->x, -Center->y, -Center->z);

	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	// Back
	glBegin(GL_POLYGON);
		glVertex3f(  Radius, -Radius, Radius );
		glVertex3f(  Radius,  Radius, Radius );
		glVertex3f( -Radius,  Radius, Radius );
		glVertex3f( -Radius, -Radius, Radius );
	glEnd();
	 
	// Right
	glBegin(GL_POLYGON);
		glVertex3f( Radius, -Radius, -Radius );
		glVertex3f( Radius,  Radius, -Radius );
		glVertex3f( Radius,  Radius,  Radius );
		glVertex3f( Radius, -Radius,  Radius );
	glEnd();
	 
	// Left
	glBegin(GL_POLYGON);
		glVertex3f( -Radius, -Radius,  Radius );
		glVertex3f( -Radius,  Radius,  Radius );
		glVertex3f( -Radius,  Radius, -Radius );
		glVertex3f( -Radius, -Radius, -Radius );
	glEnd();
	 
	// Top
	glBegin(GL_POLYGON);
		glVertex3f(  Radius,  Radius,  Radius );
		glVertex3f(  Radius,  Radius, -Radius );
		glVertex3f( -Radius,  Radius, -Radius );
		glVertex3f( -Radius,  Radius,  Radius );
	glEnd();
	 
	// Bottom
	glBegin(GL_POLYGON);
		glVertex3f(  Radius, -Radius, -Radius );
		glVertex3f(  Radius, -Radius,  Radius );
		glVertex3f( -Radius, -Radius,  Radius );
		glVertex3f( -Radius, -Radius, -Radius );
	glEnd();

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glTranslatef(Center->x, Center->y, Center->z);
}