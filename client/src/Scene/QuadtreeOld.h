#ifndef TERRAIN_QUADTREE_H
#define TERRAIN_QUADTREE_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Terrain/Terrain.h>
#include <Terrain/Frustum.h>

#define QUAD_NODE_TYPE_NULL			0x00
#define QUAD_NODE_TYPE_ROOT			0x01
#define QUAD_NODE_TYPE_NODE			0x02
#define QUAD_NODE_TYPE_LEAF			0x03

#define QUAD_POSITION_TOP_LEFT		0x00
#define QUAD_POSITION_TOP_RIGHT		0x01
#define QUAD_POSITION_BOTTOM_LEFT	0x02
#define QUAD_POSITION_BOTTOM_RIGHT	0x03

struct QuadNode
{
	// struct TerrainEntity * EntityList;
	struct Vector3f Bounds[4], Center;
	struct QuadNode * Child[4], * Parent;
	UInt32 Type;
};

void QuadNodeInitialize(struct QuadNode * Node, UInt32 Type)
{
	UInt32 i;

	for (i = 0; i < 4; i++)
		Node->Child[i] = NULL;

	Node->Type = Type;
}

void QuadNodeSetBounds(struct QuadNode * Node, struct Vector3f * Bounds)
{
	UInt32 i;

	for (i = 0; i < 4; i++)
		Vector3fCopy(Node->Bounds[i], Bounds[i]);
}

//void QuadNodeCreate(struct QuadNode * Node, struct Vector3f * Bounds)
//{
//	QuadNodeInitialize(Node);
//	QuadNodeSetBounds(Bounds);
//}

struct QuadNode * QuadNodeCreate()
{
	return (struct QuadNode*)malloc(sizeof(struct QuadNode));
}

void QuadNodeDelete(struct QuadNode * Node)
{
	UInt32 i;

	// Delete the children
	for (i = 0; i < 4; i++)
		QuadNodeDelete(Node->Child[i]);

	// Delete the node
	Delete(Node);
}

void QuadTreeInitialize(float Size)
{
	// Allocate memory to root
	QuadTreeRoot = QuadNodeCreate();

	// Initialize the root
	QuadNodeInitialize(QuadTreeRoot, QUAD_NODE_TYPE_ROOT);

	// Set quad tree size
	QuadTreeSetNodeBounds(QuadTreeRoot, Size, NULL, QUAD_POSITION_TOP_LEFT);
}

void QuadTreeDelete()
{
	// Delete recursively
	QuadNodeDelete(QuadTreeRoot);
}

//void QuadTreeCreateNode(struct Vector3f * Bounds)
//{
//	// Alloc the new node
//	struct QuadNode * Node = QuadNodeCreate();
//
//	// It should be regular and power of two
//	float Size = Bounds[1].x - Bounds[0].x;
//
//	// Initialize the node
//	QuadNodeInitialize(Node, 
//
//	Node->Center = (bound[3] - bound[0]) * 0.5 + bound[0];
//}

void QuadTreeSetNodeBounds(struct QuadNode * Node, float Size, struct Vector3f * Offset, UInt32 QuadPosition)
{
	struct Vector3f Shift = { 0.0f, 0.0f, 0.0f };

	if (QuadPosition == QUAD_POSITION_TOP_RIGHT)
	{
		Vector3fSet(Shift, Size, 0.0f, 0.0f);
	}
	else if (QuadPosition == QUAD_POSITION_BOTTOM_LEFT)
	{
		Vector3fSet(Shift, 0.0f, 0.0f, Size);
	}
	else if (QuadPosition == QUAD_POSITION_BOTTOM_RIGHT)
	{
		Vector3fSet(Shift, Size, 0.0f, Size);
	}

	if (Offset)
		Vector3fAdd(Shift, Offset);

	Vector3fCopy(Node->Bounds[0], Shift);
	Vector3fCopy(Node->Bounds[1], Shift); Vector3fIncrement(Node->Bounds[1], Size, 0.0f, 0.0f);
	Vector3fCopy(Node->Bounds[2], Shift); Vector3fIncrement(Node->Bounds[2], 0.0f, 0.0f, Size);
	Vector3fCopy(Node->Bounds[3], Shift); Vector3fIncrement(Node->Bounds[3], Size, 0.0f, Size);
}

#endif // TERRAIN_QUADTREE_H