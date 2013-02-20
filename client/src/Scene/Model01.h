#ifndef TERRAIN_MODEL_H
#define TERRAIN_MODEL_H

////////////////////////////////////////////////////////////
// References :
//		[0] Copyright (c) 2005-2007 David HENRY
//			http://tfc.duke.free.fr/coding/md5-specs-en.html
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Config.h>
#include <Math/Geometry/BoundingBox.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
/*
struct ModelJoint	///< Joint
{
	char Name[64];
	Int32 Parent;

	vec3_t Pos;
	quat_t Orient;
};

struct ModelVertex	///< Vertex
{
	vec2_t st;

	UInt32 Start; ///< Start weight
	UInt32 Count; ///< Weight count
};


struct ModelTriangle ///< Triangle
{
	UInt32 Index[3];
};

struct ModelWeight	///< Weight
{
	UInt32 Joint;
	float Bias;

	vec3_t Pos;
};

struct ModelMesh ///< Mesh
{
	struct ModelVertex * Vertices;
	struct ModelTriangle * Triangles;
	struct ModelWeight * Weights;

	UInt32 VertsCount;
	UInt32 TrisCount;
	UInt32 WeightsCount;

	char Shader[0xFF];
};

struct ModelAnatomy ///< Model anatomy
{
	struct ModelJoint * Skeleton;
	struct ModelMesh * Meshes;

	UInt32 JointsCount;
	UInt32 MeshesCount;
};

struct ModelAnim ///< Animation data
{
	UInt32 FramesCount;
	UInt32 JointsCount;
	UInt32 FrameRate;

	struct ModelJoint ** SkelFrames;
	struct BoundingBox * BBoxes;
};

struct ModelAnimInfo ///< Animation info
{
	UInt32 CurrFrame;
	UInt32 NextFrame;

	double LastTime;
	double MaxTime;
};

struct ModelGeometry ///< Model vertex geometry
{
	vec3_t *	VertexArray;
	UInt32				VertexCount;
	GLuint *			IndexArray;
	UInt32				TriangleCount;
};

struct ModelType ///< Model structure
{
	struct ModelAnatomy		Anatomy;
	struct ModelAnim		Anim;
	struct ModelAnimInfo	AnimInfo;
	bool					Animated;
	struct ModelGeometry	Geometry;
};


//struct ModelType md5file;v
//struct ModelAnim md5Anim;v
//
//bool Animated = false;v
//
//struct ModelJoint *Skeleton = NULL;
//struct ModelAnimInfo AnimInfo;v
//
// vertex array related stuff
//UInt32 MaxVerts = 0;v
//UInt32 MaxTris = 0;v
//
//vec3_t *vertexArray = NULL;v
//GLuint *vertexIndices = NULL;v


////////////////////////////////////////////////////////////
// Model mesh prototypes
////////////////////////////////////////////////////////////

struct ModelType * ModelCreate();
void ModelDestroy(struct ModelType * Model);
void ModelPrepareMesh(struct ModelMesh * Mesh, struct ModelJoint * Skeleton, float Scale);
void ModelVertexAlloc();
void ModelVertexDestroy();
void ModelDrawSkeleton(struct ModelJoint * Skeleton, UInt32 JointsCount, float Scale);

////////////////////////////////////////////////////////////
// Model animation prototypes
////////////////////////////////////////////////////////////

bool ModelAnimCheck(struct ModelType * Model, struct ModelAnim * Anim);
void ModelAnimDestroy(struct ModelAnim * Anim);
void ModelInterpolate(struct ModelJoint * SkelA, struct ModelJoint * SkelB, UInt32 JointsCount, float Interp, struct ModelJoint * Out);
void ModelAnimate(struct ModelAnim * Anim, struct ModelAnimInfo * AnimInfo, double Delta);
*/
#endif // TERRAIN_MODEL_H
