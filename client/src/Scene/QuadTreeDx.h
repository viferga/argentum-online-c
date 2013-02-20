#ifndef TERRAIN_QUADTREE_H
#define TERRAIN_QUADTREE_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Terrain/Terrain.h>
#include <Terrain/Frustum.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define QUADTREE_MAX_TRIANGLES	10000

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////

/*
struct QuadNode
{
	struct Vector2f Position;
	float Radius;
	UInt32 TriangleCount;
	struct Vector3f * VertexArray;
	GLfloat * Vertices;
	GLubyte * Indices;
	struct QuadNode * Child[4], * Parent;
	UInt32 Type;
};*/

struct NodeType
{
    float positionX, positionZ, width;
	int triangleCount;
	GLubyte * indices;
	GLfloat * vertices;
	struct Vector3f * vertexArray;
    struct NodeType * nodes[4];
};

struct QuadTreeType
{
	int triangleCount, drawCount;
	struct VertexType* vertexList;
	struct NodeType * parentNode;
};

bool QuadTreeInitialize(struct QuadTreeType * QuadTree, struct TerrainType * Terrain);

void QuadTreeDestroy(struct QuadTreeType * QuadTree);

void QuadTreeRender(struct QuadTreeType * QuadTree, struct FrustumType * Frustum);

void QuadTreeCalculateMeshDimensions(struct QuadTreeType * QuadTree, int vertexCount, float * centerX, float * centerZ, float * meshWidth);

void QuadTreeCreateNode(struct QuadTreeType * QuadTree, struct NodeType* node, float positionX, float positionZ, float width);

int QuadTreeCountTriangles(struct QuadTreeType * QuadTree, float positionX, float positionZ, float width);

bool QuadTreeIsTriangleContained(struct QuadTreeType * QuadTree, int index, float positionX, float positionZ, float width);

void QuadTreeReleaseNode(struct NodeType* node);

void QuadTreeRenderNode(struct QuadTreeType * QuadTree, struct NodeType* node, struct FrustumType * Frustum);

bool QuadTreeGetHeightAtPosition(struct QuadTreeType * QuadTree, float positionX, float positionZ, float * height);

void QuadTreeFindNode(struct NodeType* node, float x, float z, float * height);

bool QuadTreeCheckHeightOfTriangle(float x, float z, float * height, float v0[3], float v1[3], float v2[3]);

#endif // TERRAIN_QUADTREE_H