#ifndef SCENE_PATCH_H
#define SCENE_PATCH_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Vector.h>
#include <Math/Geometry/Bounding/Frustum.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct TriangleNode
{
	struct TriangleNode * LeftChild;	//< Conectivity information
	struct TriangleNode * RightChild;

	struct TriangleNode * BaseNeighbor;	//< Down / base neighbor
	struct TriangleNode * LeftNeighbor;
	struct TriangleNode * RightNeighbor;

	struct TriangleNode * Parent;		//< Parent node

	int8	Deff;						//< Frame to defer the variance computation 
	int8	Fov;						//< FOV information
	uint32	ParentId;					//< Id of the #patch# this node is child of
	float	LastVariance;				//< Last computed variance
	int32	IndexBufferId; 				//< Index in the vertex buffer for rendering
										//< the index points the the split vertex of the hipotenuse
};

struct TrianglePoolType
{
	uint32					Count;
	uint32					Size;
	struct TriangleNode *	Nodes;
};

struct PatchType
{
	uint8 *				HeightMap;			//< Pointer to height field
	struct Vector2f		Position;			//< Patch offset position

	uint8 *				VarianceLeft;		//< [1 << PATCH_VARIANCE_DEPTH]
	uint8 *				VarianceRight;

	uint8 *				CurrentVariance;
	bool				VarianceDirty;
	bool				Visible;

	float				MinHeight, MaxHeight;

	struct TriangleNode BaseLeft;
	struct TriangleNode BaseRight;
};

////////////////////////////////////////////////////////////
/// Allocate a TriangleNode from the pool
////////////////////////////////////////////////////////////
struct TriangleNode * TrianglePoolAllocate(struct TrianglePoolType * TrianglePool);

////////////////////////////////////////////////////////////
/// Initialize the pool
////////////////////////////////////////////////////////////
void TrianglePoolCreate(struct TrianglePoolType * Pool, uint32 Size);

////////////////////////////////////////////////////////////
/// Destroy the pool
////////////////////////////////////////////////////////////
void TrianglePoolDestroy(struct TrianglePoolType * Pool);

////////////////////////////////////////////////////////////
/// Initialize a patch
////////////////////////////////////////////////////////////
void PatchCreate(struct PatchType * Patch, struct Vector2f * Position, uint8 * HeightMap);

////////////////////////////////////////////////////////////
/// Destroy a patch
////////////////////////////////////////////////////////////
void PatchDestroy(struct PatchType * Patch);

////////////////////////////////////////////////////////////
/// Reset the patch
////////////////////////////////////////////////////////////
void PatchReset(struct PatchType * Patch);

////////////////////////////////////////////////////////////
/// Set patch's visibility flag
////////////////////////////////////////////////////////////
void PatchSetVisibility(struct PatchType * Patch, struct FrustumType * Frustum);

////////////////////////////////////////////////////////////
/// Render the mesh
////////////////////////////////////////////////////////////
void PatchRender(struct PatchType * Patch);

////////////////////////////////////////////////////////////
/// Split a single Triangle and link it into the mesh
////////////////////////////////////////////////////////////
void PatchSplit(struct TrianglePoolType * TrianglePool, struct TriangleNode * Triangle);

#endif // SCENE_PATCH_H
