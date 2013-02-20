////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Terrain/QuadTree.h>

#ifdef DEBUG
#include <stdio.h>
#endif

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

struct QuadTreeType * QuadTreeCreate(struct BoundingQuad * Quad, UInt32 Type, UInt32 Depth)
{
	struct QuadTreeType * QuadTree = (struct QuadTreeType *)malloc(sizeof(struct QuadTreeType));

	if (QuadTree != NULL)
	{
		QuadTree->Quad = BoundingQuadCreate();

		if (QuadTree->Quad)
		{
			UInt32 i;

			if (Quad)
			{
				// Only recalculate if it is a root node
				BoundingQuadCopy(QuadTree->Quad, Quad, (bool)(Type == QUAD_NODE_TYPE_ROOT));
			}
			else
			{
				BoundingQuadSetEx(QuadTree->Quad, 0.0f, 0.0f, 100.0f, 100.0f);
			}

			// Depth
			QuadTree->Depth = Depth;

			// Type
			QuadTree->Type = Type;

			// Children
			for (i = 0; i < QUADTREE_NODE_SIZE; i++)
			{
				QuadTree->Child[i] = NULL;
			}

			QuadTree->Parent = NULL;

			return QuadTree;
		}

		free(QuadTree);
	}

	return NULL;
}

void QuadTreeCreateChildren(struct QuadTreeType * QuadTree)
{
    if (QuadTree)
	{
        if (QuadTree->Type != QUAD_NODE_TYPE_NODE)
		{

			UInt32 i;
			struct BoundingQuad TempQuad;

			// Top left
			BoundingQuadSet(&TempQuad, &QuadTree->Quad->Bounds[0], &QuadTree->Quad->Center);
			QuadTree->Child[QUADTREE_NODE_TOP_LEFT] = QuadTreeCreate(&TempQuad, QUAD_NODE_TYPE_LEAF, (QuadTree->Depth + 1));

			// Top right
			BoundingQuadSetEx(&TempQuad, QuadTree->Quad->Center[0], QuadTree->Quad->Bounds[0][1], QuadTree->Quad->Bounds[1][0], QuadTree->Quad->Center[1]);
			QuadTree->Child[QUADTREE_NODE_TOP_RIGHT] = QuadTreeCreate(&TempQuad, QUAD_NODE_TYPE_LEAF, (QuadTree->Depth + 1));

			// Bottom left
			BoundingQuadSetEx(&TempQuad, QuadTree->Quad->Bounds[0][0], QuadTree->Quad->Center[1], QuadTree->Quad->Center[0], QuadTree->Quad->Bounds[1][1]);
			QuadTree->Child[QUADTREE_NODE_BOTTOM_LEFT] = QuadTreeCreate(&TempQuad, QUAD_NODE_TYPE_LEAF, (QuadTree->Depth + 1));

			// Bottom right
			BoundingQuadSet(&TempQuad, &QuadTree->Quad->Center, &QuadTree->Quad->Bounds[1]);
			QuadTree->Child[QUADTREE_NODE_BOTTOM_RIGHT] = QuadTreeCreate(&TempQuad, QUAD_NODE_TYPE_LEAF, (QuadTree->Depth + 1));

            // Set the current type
            if (QuadTree->Type != QUAD_NODE_TYPE_ROOT)
			{
                QuadTree->Type = QUAD_NODE_TYPE_NODE;
            }

			for (i = 0; i < QUADTREE_NODE_SIZE; i++)
			{
				QuadTree->Child[i]->Parent = QuadTree;
			}
		}
	}
}

void QuadTreeDestroyBranch(struct QuadTreeType * QuadTree)
{
	if (QuadTree == NULL)
	{
		return;
	}

	BoundingQuadDestroy(QuadTree->Quad);

	if (QuadTree->Type != QUAD_NODE_TYPE_LEAF)
	{
		UInt32 i;

		for (i = 0; i < QUADTREE_NODE_SIZE; i++)
		{
			QuadTreeDestroy(QuadTree->Child[i]);
		}
	}

	free(QuadTree);
}

void QuadTreeDestroy(struct QuadTreeType * QuadTree)
{
	if (QuadTree->Type != QUAD_NODE_TYPE_ROOT)
	{
		UInt32 i;

		for (i = 0; i < QUADTREE_NODE_SIZE; i++)
		{
			QuadTreeDestroyBranch(QuadTree->Child[i]);

			QuadTree->Child[i] = NULL;
		}

		QuadTree->Type = QUAD_NODE_TYPE_LEAF;
	}
	else
	{
		QuadTreeDestroyBranch(QuadTree);
	}
}
/*
void QuadTreeRender(struct QuadTreeType * QuadTree, struct CameraType * Camera)
{
	/// TODO?
}
*/
void QuadTreeDebug(struct QuadTreeType * QuadTree)
{
    #ifdef DEBUG
		printf("debuging QuadTree 0x%p\n", QuadTree);
		printf("Quad: (%.1f,%.1f) (%.1f,%.1f) (%.1f,%.1f)\n", QuadTree->Quad->Bounds[0][0], QuadTree->Quad->Bounds[0][1],
										QuadTree->Quad->Bounds[1][0], QuadTree->Quad->Bounds[1][1],
										QuadTree->Quad->Center[0], QuadTree->Quad->Center[1]);
		printf("type: %d - depth: %d - parent: 0x%p\n\n", QuadTree->Type, QuadTree->Depth, QuadTree->Parent);

		if (QuadTree->Type != QUAD_NODE_TYPE_LEAF)
		{
			UInt32 i;

			for (i = 0; i < QUADTREE_NODE_SIZE; i++)
			{
				QuadTreeDebug(QuadTree->Child[i]);
			}
		}
    #endif
}

bool QuadTreeCheckIntersection(struct QuadTreeType * QuadTree, struct EntityType * Entity)
{
    // check intersection between entity and Quad tree node
    switch (Entity->Type)
	{
        case ENTITY_TERRAIN :
		{
			return false;
			//struct BoundingQuad Quad = Entity->Attr.Terrain->
			//return (bool)(BoundingQuadCollision(QuadTree->Quad, Entity->Attr.Terrain->Quad) != BOUNDING_QUAD_OUTSIDE);
        }

        case ENTITY_MODEL :
		{
            return false;
        }

        case ENTITY_PARTICLE :
		{
            //return BoundingQuadContains(QuadTree->Quad, Entity->Position[0], Entity->Position[2], Entity->Attr.Particle->Radius);
        }

        case ENTITY_TRIGGER :
		{
            //return BoundingQuadContains(QuadTree->Quad, Entity->Position[0], Entity->Position[2], Entity->Attr.Trigger->Radius);
        }

        case ENTITY_LIGHT :
		{
            //return BoundingQuadContains(QuadTree->Quad, Entity->Position[0], Entity->Position[2], Entity->Attr.Light->Radius);
        }

        default : return false;
    }

	return false;
}



////////////////////////////

/////////////////////////////

void QuadTreeAddEntity(struct QuadTreeType * QuadTree, struct EntityType * Entity)
{
	if (QuadTree->Type == QUAD_NODE_TYPE_LEAF &&
		QuadTree->Depth	< QUADTREE_MAX_DEPTH &&
		QuadTree->Size > QUADTREE_MAX_ENTITIES)
	{
		QuadTreeCreateChildren(QuadTree);
	}
/*
	if (QuadTree->Type != QUAD_NODE_TYPE_LEAF)
	{
		QuadTreeUpdateEntity(QuadTree, Entity, true);
	}
	else
	{
		QuadTree->EntityList[QuadTree->EntitySize++] = Entity;
	}
*/
}

void QuadTreeRemoveEntity(struct QuadTreeType * QuadTree, struct EntityType * Entity)
{
	/*
	if (QuadTree->Type != QUAD_NODE_TYPE_LEAF && QuadTree->EntitySize < QUADTREE_MIN_ENTITIES)
	{
		QuadTreeDestroyChildren(QuadTree);
	}

	if (QuadTree->Type != QUAD_NODE_TYPE_LEAF)
	{
		// Update if has children
		QuadTreeUpdateEntity(QuadTree, Entity, false);
	}
	else
	{
		UInt32 i;

		// Erase from list otherwise
		for (i = 0; i < QuadTree->EntitySize; i++)
		{
			if (QuadTree->EntityList[i] == Entity)
			{
				QuadTree->EntitySize--;

				// Update entity list
				if (i != QuadTree->EntitySize)
				{
					UInt32 j;

					for (j = i; j < QuadTree->EntitySize; j++)
					{
						QuadTree->EntityList[j] = QuadTree->EntityList[j + 1];
					}
				}

				QuadTree->EntityList[QuadTree->EntitySize] = NULL;
			}
		}
	}*/
}

////////////////////////////////////////////////////////////
/// Adds an entity to or removes one from the
/// children of this node
////////////////////////////////////////////////////////////
void QuadTreeUpdateEntity(struct QuadTreeType * QuadTree, struct EntityType * Entity, bool AddEntity)
{
	// Figure out in which child(ren) the entity belongs
	//if (x  Entity->Position->x)
	// TODO: Debug please.. I don't know which Position belongs to any entity


	//UInt32 i;

	// Figure out in which child(ren) the entity belongs

	//for (i = 0; i < QUADTREE_NODE_SIZE; i++)
	//{
		//if 
	//}

		/*
	for (i = 0; i < 2; i++)
	{
		if (i == 0)
			if (x - guy->Radius() > centerX)
				continue;
		else if (x + guy->Radius() < centerX)
			continue;
		
		for (j = 0; j < 2; j++)
		{
			if (j == 0)
				if (z - guy->Radius() > centerZ)
					continue;
			else if (z + guy->Radius() < centerZ)
				continue;
			
			// Add or remove the entity
			if (AddEntity)
			{
				// children[i][j]->add(guy);
			}
			else
			{
				// children[i][j]->remove(guy, x, z);
			}
		}
	}*/
}

void QuadTreeCollectEntities(struct QuadTreeType * QuadTree, struct EntityType** List, UInt32 * Size)
{
	/*
	UInt32 i;

	if (QuadTree->Type != QUAD_NODE_TYPE_LEAF)
	{
		for (i = 0; i < QUADTREE_NODE_SIZE; i++)
		{
			QuadTreeCollectEntities(QuadTree->Child[i], List, Size);
		}
	}
	else
	{
		for (i = 0; i < QuadTree->EntitySize; i++)
		{
			List[*Size++] = QuadTree->EntityList[i];
		}
	}
	*/
}

// Rendering

struct TerrainNode
{
	struct TerrainType * Terrain;
	struct TerrainNode * Next;
} * TerrainHead, * TerrainCurrent;

//struct TriggerNode
//{
//	struct TriggerType * Trigger;
//	struct TriggerNode * Next;
//} * TriggerListHead;

void QuadTreeRenderNode(struct QuadTreeType * QuadTree, struct FrustumType * Frustum)
{
	/*
	vec3_t Position = { QuadTree->Center[0], 0.0f, QuadTree->Center[1] };

	if (FrustumCheckCube(Frustum, &Position,(QuadTree->Bounds[1][0] - QuadTree->Bounds[0].x) / 2.0f))
	{
		if (QuadTree->Type != QUAD_NODE_TYPE_LEAF)
		{
			UInt32 i;

			for (i = 0; i < QUADTREE_NODE_SIZE; i++)
			{
				QuadTreeRenderNode(QuadTree->Child[i], Frustum);
			}
		}
		else
		{
			UInt32 i;

			for (i = 0; i < QuadTree->EntitySize; i++)
			{
				if (QuadTree->EntityList[i] != NULL)
				{
					switch (QuadTree->EntityList[i]->Type)
					{
						case ENTITY_TERRAIN :
						{
							// if (terrain was subdivided || camera pos updated)
							// {

							// TODO: only alloc required nodes
							TerrainCurrent = (struct TerrainNode*)malloc(sizeof(struct TerrainNode));
							
							TerrainCurrent->Terrain = QuadTree->EntityList[i]->Attributes.Terrain;

							TerrainCurrent->Next = TerrainHead;

							TerrainHead = TerrainCurrent;
							// }
							break;
						}
						
						case ENTITY_TRIGGER :
						{
							// ..
							break;
						}

						// ..

						default :
							break;
					}
				}
			}
		}
	}
	*/

}

void QuadTreeRender(struct QuadTreeType * Root, struct FrustumType * Frustum)
{

	

	/*
	// if (something was updated in the terrain)
	// {
		// if (terrain was subdivided || camera pos updated)
		// {
	TerrainHead = TerrainCurrent = NULL;
		// }

	// Collect the list of entities
	QuadTreeRenderNode(Root, Frustum);
	// }
	// else
	// {

	TerrainCurrent = TerrainHead;

	while (TerrainCurrent)
	{
		struct TerrainNode * TempNode;
		// Render terrain
		// TerrainRenderNode(TerrainCurrent->Terrain);		

		// TempNode only for now!!! TODO: update list and create/delete only the required nodes
		TempNode = TerrainCurrent;

		TerrainCurrent = TerrainCurrent->Next;

		// Nooooooo!! XD
		Delete(TempNode);
	}

	// Render other things..



	// }
*/

}