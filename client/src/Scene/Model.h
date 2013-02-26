#ifndef SCENE_MODEL_H
#define SCENE_MODEL_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>
#include <Graphics/Device.h> //todo: remove this
#include <Math/Geometry/Vector.h>
#include <Math/Geometry/Quaternion.h>
#include <Math/Geometry/Bounding/Box.h>
#include <Scene/ModelLoader.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define MODEL_MATERIAL_TEXTURE		0x00
#define MODEL_MATERIAL_DIFFUSE		0x01
#define MODEL_MATERIAL_SPECULAR		0x02
#define MODEL_MATERIAL_NORMAL		0x03
#define MODEL_MATERIAL_HEIGHT		0x04
#define MODEL_MATERIAL_BUMP			0x05
#define MODEL_MATERIAL_SIZE			0x06

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct ModelJoint
{
	char				Name[64];
	int32				Parent;
	int32 *				Children;
	struct Vector3f		Position;
	struct Quaternion	Orient;
};

struct ModelJointInfo // Hierarchy Element
{
	char  Name[64];
	int32 Parent;
	int32 Flags;
	int32 StartIndex;
};

struct ModelVertex
{
	struct Vector2f Coords;
	int32			Start; // Start weight
	int32			Count; // Weight count
};

struct ModelWeight
{
	int32			Joint;
	float			Bias;
	struct Vector3f Position;
	struct Vector3f Normal;
	struct Vector3f Tangent;
};

struct ModelTriangle
{
	int32 Index[3];
};

struct ModelMaterial
{
	char FileName[MODEL_MATERIAL_SIZE][0xFF];
	uint32 TextureId[MODEL_MATERIAL_SIZE];
};

struct ModelMesh
{
	struct ModelVertex * Vertices;
	uint32 VertCount;

	struct ModelTriangle * Triangles;
	uint32 TriangleCount;

	struct ModelWeight * Weights;
	uint32 WeightCount;
	
	char Shader[0xFF];
	struct ModelMaterial * Material;
};

struct ModelAnimation
{
	struct ModelJoint ** Joints;
	uint32 JointCount;
	
	struct ModelJoint * BaseFrame;
	uint32 BaseFrameCount;
	uint32 FrameCount;
	uint32 FrameRate;
	
	float ** Frames;

	struct ModelJointInfo * Hierarchy;
	uint32 HierarchyCount;

	struct BoundingBox * Boxes;
	uint32 BoxesCount;

	uint32 AnimatedComponents;
};

struct ModelType
{
	char AnimationName[0xFF];
	struct ModelAnimation * Animation;
	float AnimCursor;

	struct ModelJoint * Joints;
	uint32 JointCount;

	char MeshName[0xFF];
	struct ModelMesh  * Meshes;
	uint32 MeshCount;

	// Double pointer (each mesh has it's own vertex/element array)
	int32 ** ElementsSkin;
	float ** VertexArraySkin;
	float ** NormalArraySkin;
	float ** TangentArraySkin;
	float ** TextureArraySkin;

	// OpenGL VBOs
	GLuint * ElementsVBO;
	GLuint * VertexVBO;
	GLuint * NormalVBO;
	GLuint * TextureVBO;

	GLint TangentLoc;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

struct ModelType * ModelCreate();

void ModelDestroy(struct ModelType * Model);

bool ModelLoad(struct ModelType * Model, char * Name);

void ModelUpdate(struct ModelType * Model, float ElapsedTime);

void ModelRender(struct ModelType * Model);

void ModelGenerateSkeletons(struct ModelType * Model);

void ModelUpdateAnim(struct ModelType * Model, int32 FrameIndex, float Percent, struct ModelJoint * Joint);


//struct ModelAnimationInfo
//{
//	int32 CurrentFrame;
//	int32 NextFrame;

//	float LastTime;
//	float MaxTime;
//};


/*

struct Frame
{
	float * animatedComponents;
    struct Joint * joints;
    float min[3]; // min point of bounding box
    float max[3]; // max point of bounding box
};


// stores data from an anim file
struct Anim
{
	int numFrames;
    int frameRate;
    int numAnimatedComponents;
    struct Frame * frames;
    struct Joint * baseJoints;
    struct JointInfo * jointInfo;
};



struct ModelType
{
	int numJoints;
	int numMeshes;
	int currAnim;
	int currFrame;
	float animTime;
	struct Frame interpFrame; // used to interpolate between frames
	
	//typedef std::map< std::string, std::pair<int, int> > TexIDMap;
	//TexIDMap texIDs; // maps texture names to IDs
                   // (texture ID, normal map ID)

	struct {
		int texture;
		int normal;
	} *texId;
	int texIdCount;

	struct Mesh **meshes;
	int meshesCount;
	
	struct Joint * joints;
	int jointsCount;

	struct Anim **anims;
	int animsCount;
	
	struct VertexInfo * vertsInfo;
	int vertexCount;
};



void ModelSetAnim(struct ModelType * Model, int animIndex, int frameIndex, float t);

void ModelSetFrame(struct ModelType * Model, int frameIndex);



void ModelRemoveRootTranslation(struct ModelType * Model);*/

#endif // SCENE_MODEL_H
