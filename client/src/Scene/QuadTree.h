#ifndef TERRAIN_QUADTREE_H
#define TERRAIN_QUADTREE_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Config.h>
#include <Terrain/Entity.h>
#include <Terrain/Frustum.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define QUAD_NODE_TYPE_NULL			0x00	///< No initialized node
#define QUAD_NODE_TYPE_ROOT			0x01	///< Root of quad tree
#define QUAD_NODE_TYPE_NODE			0x02	///< Default node (with children)
#define QUAD_NODE_TYPE_LEAF			0x03	///< Leaf node (without children)

#define QUADTREE_MAX_DEPTH			0x0F
#define QUADTREE_MIN_ENTITIES		0x02
#define QUADTREE_MAX_ENTITIES		0x08
//#define QUADTREE_ABS_ENTITIES		QUADTREE_MAX_DEPTH * QUADTREE_MAX_ENTITIES

#define QUADTREE_NODE_TOP_LEFT		0x00
#define QUADTREE_NODE_TOP_RIGHT		0x01
#define QUADTREE_NODE_BOTTOM_LEFT	0x02
#define QUADTREE_NODE_BOTTOM_RIGHT	0x03

#define QUADTREE_NODE_SIZE			0x04

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct QuadTreeType
{
	struct BoundingQuad * Quad;									///< 2D bounds of the quad tree node
	struct QuadTreeType * Child[QUADTREE_NODE_SIZE], * Parent;	///< Children and parent nodes
	UInt32				  Type;									///< Quad tree node type
	UInt32				  Depth;								///< The depth of node in the tree
	struct EntityNode *	  Head;									///< List of entities
	UInt32				  Size;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

struct QuadTreeType * QuadTreeCreate(struct BoundingQuad * Quad, UInt32 Type, UInt32 Depth);

void QuadTreeCreateChildren(struct QuadTreeType * QuadTree);

void QuadTreeDestroy(struct QuadTreeType * QuadTree);

void QuadTreeDestroyChildren(struct QuadTreeType * QuadTree);

// void QuadTreeRender(struct QuadTreeType * QuadTree, struct CameraType * Camera);

#ifdef DEBUG
	void QuadTreeDebug(struct QuadTreeType * QuadTree);
#endif

bool QuadTreeCheckIntersection(struct QuadTreeType * QuadTree, struct EntityType * Entity);

void QuadTreeAddEntity(struct QuadTreeType * QuadTree, struct EntityType * Entity);

void QuadTreeRemoveEntity(struct QuadTreeType * QuadTree, struct EntityType * Entity);

void QuadTreePurge(struct QuadTreeType * QuadTree);

void QuadTreeCollect(struct QuadTreeType * QuadTree, struct EntityNode * Head, bool DeleteNodes);

////////////////////////////////////////////////////////////
/// Adds an entity to or removes one from the
/// children of this node
////////////////////////////////////////////////////////////
//void QuadTreeUpdateEntity(struct QuadTreeType * QuadTree, struct EntityType * Entity, bool AddEntity);

//void QuadTreeCollectEntities(struct QuadTreeType * QuadTree, struct EntityType** List, UInt32 * Size);

#endif // TERRAIN_QUADTREE_H