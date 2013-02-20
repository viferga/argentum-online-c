#include <Terrain/Model.h>
#include <System/IOHelper.h>
#include <System/Error.h>
/*
struct JointInfo	///< Joint info
{
  char Name[64];
  Int32 Parent;
  UInt32 Flags;
  UInt32 StartIndex;
};

struct BaseFrameJoint ///< Base frame Joint
{
  vec3_t Pos;
  quat_t Orient;
};

////////////////////////////////////////////////////////////
// MD5 Mesh prototypes
////////////////////////////////////////////////////////////


// Allocate a model in memory
struct ModelType * ModelCreate()
{
	struct ModelType * Model = (struct ModelType*)malloc(sizeof(struct ModelType));

	if (Model == NULL)
		return NULL;

	Model->Anatomy.Skeleton = NULL;
	Model->Anatomy.Meshes = NULL;
	Model->Anatomy.JointsCount = Model->Anatomy.MeshesCount = 0;

	Model->Anim.FramesCount = Model->Anim.JointsCount = Model->Anim.FrameRate = 0;
	Model->Anim.SkelFrames = NULL;
	Model->Anim.BBoxes = NULL;

	Model->AnimInfo.CurrFrame = Model->AnimInfo.NextFrame = 0;
	Model->AnimInfo.LastTime = Model->AnimInfo.MaxTime = 0.0;

	Model->Animated = false;

	Model->Geometry.VertexArray = NULL;
	Model->Geometry.IndexArray = NULL;
	Model->Geometry.VertexCount = Model->Geometry.TriangleCount = 0;

	return Model;
}

// Free resources allocated for the model
void ModelDestroy(struct ModelType * Model)
{
	Delete(Model->Anatomy.Skeleton);

	if (Model->Anatomy.Meshes != NULL)
	{
		UInt32 i;

		// Free mesh data
		for (i = 0; i < Model->Anatomy.MeshesCount; ++i)
		{
			Delete(Model->Anatomy.Meshes[i].Vertices);
	
			Delete(Model->Anatomy.Meshes[i].Triangles);
	
			Delete(Model->Anatomy.Meshes[i].Weights);
		}

		Delete(Model->Anatomy.Meshes);
	}

	// Free geometry
	Delete(Model->Geometry.VertexArray);
	Delete(Model->Geometry.IndexArray);
}

//////////////////////////////////////////////

// Prepare a mesh for drawing. Compute mesh's final vertex positions
// given a skeleton.  Put the vertices in vertex arrays.
void ModelPrepareMesh(struct ModelMesh * Mesh, struct ModelJoint * Skeleton, float Scale)
{
	UInt32 i, j, k;

	// Setup vertex indices
	for (k = 0, i = 0; i < Mesh->TrisCount; ++i)
	{
		for (j = 0; j < 3; ++j, ++k)
			vertexIndices[k] = Mesh->Triangles[i].Index[j];
	}

	// Setup Vertices
	for (i = 0; i < Mesh->VertsCount; ++i)
	{
		vec3_t finalVertex = { 0.0f, 0.0f, 0.0f };

		// Calculate final vertex to draw with weights
		for (j = 0; j < Mesh->Vertices[i].Count; ++j)
		{
			struct ModelWeight * Weight = &Mesh->Weights[Mesh->Vertices[i].Start + j];
			struct ModelJoint * Joint = &Skeleton[Weight->Joint];

			// Calculate transformed vertex for this weight
			vec3_t wv;
			QuaternionRotatePoint(&Joint->Orient, &Weight->Pos, &wv);

			// The sum of all Weight->Bias should be 1.0
			finalVertex.x += (Joint->Pos.x + wv.x) * Weight->Bias;
			finalVertex.y += (Joint->Pos.y + wv.y) * Weight->Bias;
			finalVertex.z += (Joint->Pos.z + wv.z) * Weight->Bias;
		}

		vertexArray[i].x = finalVertex.x * Scale;
		vertexArray[i].y = finalVertex.y * Scale;
		vertexArray[i].z = finalVertex.z * Scale;
	}
}

void ModelVertexAlloc()
{
	vertexArray = (vec3_t*)malloc(sizeof(vec3_t) * MaxVerts);
	vertexIndices = (GLuint*)malloc(sizeof(GLuint) * MaxTris * 3);
}

// Draw the Skeleton as lines and points (for Joints)
void ModelDrawSkeleton(struct ModelJoint * Skeleton, UInt32 JointsCount, float Scale)
{
	UInt32 i;

	// Draw each Joint
	glPointSize(5.0f);
	glColor3f(1.0f, 0.0f, 0.0f);
	
	glBegin (GL_POINTS);
		for (i = 0; i < JointsCount; ++i)
			glVertex3f(Skeleton[i].Pos.x * Scale, Skeleton[i].Pos.y * Scale, Skeleton[i].Pos.z * Scale);
	glEnd();
	
	glPointSize(1.0f);

	// Draw each bone
	glColor3f(0.0f, 1.0f, 0.0f);
	
	glBegin(GL_LINES);

		for (i = 0; i < JointsCount; ++i)
		{
			if (Skeleton[i].Parent != -1)
			{
				glVertex3f(Skeleton[Skeleton[i].Parent].Pos.x * Scale,
						   Skeleton[Skeleton[i].Parent].Pos.y * Scale,
						   Skeleton[Skeleton[i].Parent].Pos.z * Scale);
				glVertex3f(Skeleton[i].Pos.x * Scale,
						   Skeleton[i].Pos.y * Scale,
						   Skeleton[i].Pos.z * Scale);
			}
		}

	glEnd();
}

////////////////////////////////////////////////////////////
// MD5 Animation prototypes
////////////////////////////////////////////////////////////


// Check if an Animation can be used for a given model.  Model's
// Skeleton and Animation's Skeleton must match
bool ModelAnimCheck(struct ModelType * Model, struct ModelAnim * Anim)
{
	UInt32 i;

	// md5Mesh and md5Anim must have the same number of Joints
	if (Model->JointsCount != Anim->JointsCount)
		return false;

	// We just check with frame[0]
	for (i = 0; i < Model->JointsCount; ++i)
	{
		// Joints must have the same Parent Index
		if (Model->Skeleton[i].Parent != Anim->SkelFrames[0][i].Parent)
			return false;

		// Joints must have the same Name
		if (strcmp(Model->Skeleton[i].Name, Anim->SkelFrames[0][i].Name) != 0)
			return false;
	}

	return true;
}

// Build Skeleton for a given frame data
static void ModelBuildSkeleton(struct JointInfo * JointInfos, struct BaseFrameJoint * BaseFrame,
							   float * AnimFrameData, struct ModelJoint * SkeletonFrame, UInt32 JointsCount)
{
	UInt32 i;

	for (i = 0; i < JointsCount; ++i)
	{
		struct BaseFrameJoint * BaseJoint = &BaseFrame[i];
		vec3_t AnimatedPos;
		quat_t AnimatedOrient;
		struct ModelJoint * CurrJoint;
		Int32 Parent;
		UInt32 j = 0;

		memcpy(&AnimatedPos, &BaseJoint->Pos, sizeof(vec3_t));
		memcpy(&AnimatedOrient, &BaseJoint->Orient, sizeof(quat_t));

		if (JointInfos[i].Flags & 1) // Tx
		{
			AnimatedPos.x = AnimFrameData[JointInfos[i].StartIndex + j];
			++j;
		}

		if (JointInfos[i].Flags & 2) // Ty
		{
			AnimatedPos.y = AnimFrameData[JointInfos[i].StartIndex + j];
			++j;
		}

		if (JointInfos[i].Flags & 4) // Tz
		{
			AnimatedPos.z = AnimFrameData[JointInfos[i].StartIndex + j];
			++j;
		}

		if (JointInfos[i].Flags & 8) // Qx
		{
			AnimatedOrient.x = AnimFrameData[JointInfos[i].StartIndex + j];
			++j;
		}

		if (JointInfos[i].Flags & 16) // Qy
		{
			AnimatedOrient.y = AnimFrameData[JointInfos[i].StartIndex + j];
			++j;
		}

		if (JointInfos[i].Flags & 32) // Qz
		{
			AnimatedOrient.z = AnimFrameData[JointInfos[i].StartIndex + j];
			++j;
		}

		// Compute Orient quaternion's w value
		QuaternionComputeW(&AnimatedOrient);

		// NOTE: we assume that this Joint's Parent has
		// already been calculated, i.e. Joint's ID should
		// never be smaller than its Parent ID.
		CurrJoint = &SkeletonFrame[i];

		Parent = JointInfos[i].Parent;
		CurrJoint->Parent = Parent;
		strcpy(CurrJoint->Name, JointInfos[i].Name);

		// Has Parent?
		if (CurrJoint->Parent < 0)
		{
			memcpy(&CurrJoint->Pos, &AnimatedPos, sizeof(vec3_t));
			memcpy(&CurrJoint->Orient, &AnimatedOrient, sizeof(quat_t));
		}
		else
		{
			struct ModelJoint *ParentJoint = &SkeletonFrame[Parent];
			vec3_t rPos; // Rotated Position

			// Add Positions
			QuaternionRotatePoint(&ParentJoint->Orient, &AnimatedPos, &rPos);
			CurrJoint->Pos.x = rPos.x + ParentJoint->Pos.x;
			CurrJoint->Pos.y = rPos.y + ParentJoint->Pos.y;
			CurrJoint->Pos.z = rPos.z + ParentJoint->Pos.z;

			// Concatenate rotations
			QuaternionMultQuaternion(&ParentJoint->Orient, &AnimatedOrient, &CurrJoint->Orient);
			QuaternionNormalize(&CurrJoint->Orient);
		}
	}
}

// Free resources allocated for the Animation
void ModelAnimDestroy(struct ModelAnim * Anim)
{
	if (Anim->SkelFrames)
	{
		UInt32 i;

		for (i = 0; i < Anim->FramesCount; ++i)
		{
			Delete(Anim->SkelFrames[i]);
		}

		Delete(Anim->SkelFrames);
	}

	BoundingBoxDestroy(Anim->BBoxes);
}

// Smoothly interpolate two Skeletons
void ModelInterpolate(struct ModelJoint * SkelA, struct ModelJoint * SkelB, UInt32 JointsCount, float Interp, struct ModelJoint * Out)
{
	UInt32 i;

	for (i = 0; i < JointsCount; ++i)
	{
		// Copy Parent Index
		Out[i].Parent = SkelA[i].Parent;

		// Linear interpolation for Position
		Out[i].Pos.x = SkelA[i].Pos.x + Interp * (SkelB[i].Pos.x - SkelA[i].Pos.x);
		Out[i].Pos.y = SkelA[i].Pos.y + Interp * (SkelB[i].Pos.y - SkelA[i].Pos.y);
		Out[i].Pos.z = SkelA[i].Pos.z + Interp * (SkelB[i].Pos.z - SkelA[i].Pos.z);

		// Spherical linear interpolation for Orientation
		QuaternionSlerp(&SkelA[i].Orient, &SkelB[i].Orient, Interp, &Out[i].Orient);
	}
}

// Perform Animation related computations.  Calculate the current and
// next frames, given a delta time.
void ModelAnimate(struct ModelAnim * Anim, struct ModelAnimInfo * AnimInfo, double Delta)
{
	UInt32 MaxFrames = Anim->FramesCount - 1;

	AnimInfo->LastTime += Delta;

	// move to next frame
	if (AnimInfo->LastTime >= AnimInfo->MaxTime)
	{
		AnimInfo->CurrFrame++;
		AnimInfo->NextFrame++;
		AnimInfo->LastTime = 0.0;

		if (AnimInfo->CurrFrame > MaxFrames)
			AnimInfo->CurrFrame = 0;

		if (AnimInfo->NextFrame > MaxFrames)
			AnimInfo->NextFrame = 0;
	}
}
*/