#ifndef SCENE_PATCH_H
#define SCENE_PATCH_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Vector.h>
#include <Math/Geometry/Bounding/Frustum.h>

#define PATCH_MAP_1024

#if defined(PATCH_MAP_2048)
#	define PATCH_MAP_SIZE		2048
#	define PATCHES_PER_SIDE		32
#elif defined(PATCH_MAP_1024)
#	define PATCH_MAP_SIZE		1024
#	define PATCHES_PER_SIDE		16
#else
#	define PATCH_MAP_SIZE		512
#	define PATCHES_PER_SIDE		8
#endif

#define PATCH_SIZE				(PATCH_MAP_SIZE / PATCHES_PER_SIDE)
#define PATCH_MULT_SCALE		0.5f
#define PATCH_VARIANCE_DEPTH	0x09	///< Should be near to sqrt(PATCH_SIZE) + 1
//#define PATCH_FRAME_VARIANCE	50		///< Beginning frame varience
#define PATCH_DESIRED_TRIANGLES 10000	///< Desired number of Binary Triangle tessellations per frame
#define PATCH_POOL_SIZE			25000

struct TriangleNode
{
	struct TriangleNode * LeftChild;
	struct TriangleNode * RightChild;
	struct TriangleNode * BaseNeighbor;
	struct TriangleNode * LeftNeighbor;
	struct TriangleNode * RightNeighbor;
};

struct TrianglePoolType
{
	uint32				TriangleCount;
	struct TriangleNode Pool[PATCH_POOL_SIZE];
};

struct PatchType
{
	uint8 *				HeightMap;
	struct Vector2f		World;

	uint8				VarianceLeft[1 << PATCH_VARIANCE_DEPTH];
	uint8				VarianceRight[1 << PATCH_VARIANCE_DEPTH];

	uint8 *				CurrentVariance;
	bool				VarianceDirty;
	bool				Visible;

	struct TriangleNode BaseLeft;
	struct TriangleNode BaseRight;
};

////////////////////////////////////////////////////////////
// Allocate a TriangleNode from the pool
////////////////////////////////////////////////////////////
struct TriangleNode * TrianglePoolAllocate(struct TrianglePoolType * TrianglePool);

////////////////////////////////////////////////////////////
/// Initialize a patch
////////////////////////////////////////////////////////////
void PatchCreate(struct PatchType * Patch,
				 int32 HeightX, int32 HeightY,
				 int32 WorldX, int32 WorldY,
				 uint8 * HeightMap);

////////////////////////////////////////////////////////////
/// Reset the patch
////////////////////////////////////////////////////////////
void PatchReset(struct PatchType * Patch);

////////////////////////////////////////////////////////////
/// Compute the variance tree for each of the binary triangles in this patch
////////////////////////////////////////////////////////////
void PatchComputeVariance(struct PatchType * Patch);

////////////////////////////////////////////////////////////
/// Set patch's visibility flag
////////////////////////////////////////////////////////////
void PatchSetVisibility(struct PatchType * Patch, struct FrustumType * Frustum);

////////////////////////////////////////////////////////////
/// Create an approximate mesh
////////////////////////////////////////////////////////////
void PatchTessellate(struct PatchType * Patch, struct TrianglePoolType * TrianglePool, struct Vector3f * Target);

////////////////////////////////////////////////////////////
/// Render the mesh
////////////////////////////////////////////////////////////
void PatchRender(struct PatchType * Patch);

////////////////////////////////////////////////////////////
/// Split a single Triangle and link it into the mesh
////////////////////////////////////////////////////////////
void PatchSplit(struct TrianglePoolType * TrianglePool, struct TriangleNode * Triangle);

////////////////////////////////////////////////////////////
/// Tessellate a Patch
/// Will continue to split until the variance metric is met
////////////////////////////////////////////////////////////
void PatchRecursTessellate(struct PatchType * Patch,
						   struct TrianglePoolType * TrianglePool,
						   struct TriangleNode * Triangle,
						   int32 LeftX,  int32 LeftY,
						   int32 RightX, int32 RightY,
						   int32 ApexX,  int32 ApexY,
						   int32 Node,
						   struct Vector3f * Target);

////////////////////////////////////////////////////////////
/// Render the tree
////////////////////////////////////////////////////////////
void PatchRecursRender(struct PatchType * Patch,
					   struct TriangleNode * Triangle,
					   int32 LeftX, int32 LeftY,
					   int32 RightX, int32 RightY,
					   int32 ApexX, int32 ApexY);

////////////////////////////////////////////////////////////
/// Computes Variance over the entire tree, does not examine
/// node relationships
////////////////////////////////////////////////////////////
uint8 PatchRecursComputeVariance(struct PatchType * Patch,
								 int32 LeftX, int32 LeftY, uint8 LeftZ,
								 int32 RightX, int32 RightY, uint8 RightZ,
								 int32 ApexX, int32 ApexY, uint8 ApexZ,
								 int32 Node);

void PatchDebugTriangles(char * Str);

#endif // SCENE_PATCH_H
