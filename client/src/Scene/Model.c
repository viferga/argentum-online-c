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

#include <Scene/Model.h>
#include <System/Memory/General.h>
#include <Graphics/Device.h>

uint32 LastSpecularId	= 0;
uint32 LastDiffuseId	= 0;
uint32 LastBumpId		= 0;

void ModelGenerateTangents(struct ModelType * Model);

void ModelGenerateVBO(struct ModelType * Model);

void ModelGenerateSkeletons(struct ModelType * Model);

void ModelGenerateSkeletonsForFrame(struct ModelType * Model, uint32 FrameIndex);

void ModelPrepareVertex(struct ModelType * Model, uint32 MeshIndex);

bool ModelCheckAnimation(struct ModelType * Model);

void ModelAnimate(struct ModelType * Model, uint32 FrameIndex, float Percent);

struct ModelType * ModelCreate()
{
	struct ModelType * Model = (struct ModelType*)(MemoryAllocate(sizeof(struct ModelType)));

	if (!Model)
		return NULL;

	Model->AnimationName[0] = NULLCHAR;
	Model->Animation = NULL;
	Model->AnimCursor = 0.0f;

	Model->Joints = NULL;
	Model->JointCount = 0;

	Model->MeshName[0] = NULLCHAR;
	Model->Meshes = NULL;
	Model->MeshCount = 0;

	Model->ElementsSkin		= NULL;
	Model->VertexArraySkin  = NULL;
	Model->NormalArraySkin  = NULL;
	Model->TangentArraySkin = NULL;
	Model->TextureArraySkin = NULL;

	Model->ElementsVBO		= NULL;
	Model->VertexVBO		= NULL;
	Model->NormalVBO		= NULL;
	Model->TextureVBO		= NULL;

	Model->TangentLoc		= 0;

	return Model;
}

void ModelDestroy(struct ModelType * Model)
{
	if (Model)
	{
		uint32 i;

		// Delete animation
		if (Model->Animation)
		{
			// Delete animation base frame
			if (Model->Animation->Joints)
			{
				for (i = 0; i < Model->Animation->FrameCount; i++)
				{
					MemoryDeallocate(Model->Animation->Joints[i]);
				}

				MemoryDeallocate(Model->Animation->Joints);
			}

			// Delete animation frames
			if (Model->Animation->Frames)
			{
				for (i = 0; i < Model->Animation->FrameCount; i++)
				{
					MemoryDeallocate(Model->Animation->Frames[i]);
				}

				MemoryDeallocate(Model->Animation->Frames);
			}

			// Delete animation base frame
			MemoryDeallocate(Model->Animation->BaseFrame);

			// Delete bounding boxes
			MemoryDeallocate(Model->Animation->Boxes);

			// Delete hierarchy
			MemoryDeallocate(Model->Animation->Hierarchy);

			// Delete animations
			MemoryDeallocate(Model->Animation);
		}

		// Delete joints
		MemoryDeallocate(Model->Joints);

		for (i = 0; i < Model->MeshCount; i++)
		{
			// Delete material
			MemoryDeallocate(Model->Meshes[i].Material);

			// Delete triangles
			MemoryDeallocate(Model->Meshes[i].Triangles);

			// Delete vertices
			MemoryDeallocate(Model->Meshes[i].Vertices);

			// Delete weights
			MemoryDeallocate(Model->Meshes[i].Weights);

			// Delete skin sub arrays
			MemoryDeallocate(Model->ElementsSkin[i]);
			MemoryDeallocate(Model->VertexArraySkin[i]);
			MemoryDeallocate(Model->NormalArraySkin[i]);
			MemoryDeallocate(Model->TangentArraySkin[i]);
			MemoryDeallocate(Model->TextureArraySkin[i]);
		}

		// Delete skin arrays
		MemoryDeallocate(Model->ElementsSkin);
		MemoryDeallocate(Model->VertexArraySkin);
		MemoryDeallocate(Model->NormalArraySkin);
		MemoryDeallocate(Model->TangentArraySkin);
		MemoryDeallocate(Model->TextureArraySkin);

		// Delete meshes
		MemoryDeallocate(Model->Meshes);

		// Delete vertex buffer objects
		MemoryDeallocate(Model->ElementsVBO);
		MemoryDeallocate(Model->VertexVBO);
		MemoryDeallocate(Model->NormalVBO);
		MemoryDeallocate(Model->TextureVBO);

		// Delete model
		MemoryDeallocate(Model);
	}
}

bool ModelLoad(struct ModelType * Model, char * MeshPath, char * AnimationPath)
{
	if (ModelLoadMesh(Model, MeshPath) && ModelLoadShaders(Model))
	{
		ModelGenerateTangents(Model);
		ModelGenerateVBO(Model);

		if (AnimationPath != NULL /*&& Model->AnimationName[0] != NULLCHAR*/)
		{
			Model->Animation = (struct ModelAnimation*)MemoryAllocate(sizeof(struct ModelAnimation));

			if (!ModelLoadAnim(Model, AnimationPath))
			{
				return false;
			}

			ModelGenerateSkeletons(Model);

			return ModelCheckAnimation(Model);
		}

		return true;
	}

	return false;
}

void ModelGenerateTangents(struct ModelType * Model)
{
	struct Vector3f * VertexFinalPos;
	struct Vector3f * NormalFinalPos;
	struct Vector3f * TangentFinalPos;

	struct ModelMesh * Mesh = NULL;
	struct ModelTriangle * Triangle = NULL;
	uint32 MeshCount;
	uint32 VerticesCount;
	uint32 TriangleCount;
	int32  WeightCount;

	for (MeshCount = 0; MeshCount < Model->MeshCount; MeshCount++)
	{
		// Calculate the vertex positions
		struct ModelVertex * VertexCurrent = NULL;

		Mesh = &Model->Meshes[MeshCount];

		VertexFinalPos = (struct Vector3f*)MemoryAllocate(sizeof(struct Vector3f) * Mesh->VertCount);
		NormalFinalPos = (struct Vector3f*)MemoryAllocate(sizeof(struct Vector3f) * Mesh->VertCount);
		TangentFinalPos = (struct Vector3f*)MemoryAllocate(sizeof(struct Vector3f) * Mesh->VertCount);

		for (VerticesCount = 0; VerticesCount < Mesh->VertCount; VerticesCount++)
		{
			struct Vector3f FinalVertex;

			Vector3fSetNull(&FinalVertex);

			VertexCurrent = &Mesh->Vertices[VerticesCount];

			for (WeightCount = 0; WeightCount < VertexCurrent->Count; WeightCount++)
			{
				int32 Index = VertexCurrent->Start + WeightCount;

				if (Index >= 0 && Index < VertexCurrent->Count)
				{
					struct ModelWeight * Weight = &Mesh->Weights[Index];
					struct ModelJoint * Joint = &Model->Joints[Weight->Joint];
					struct Vector3f Displacement;

					QuaternionRotatePoint(&Joint->Orient, &Weight->Position, &Displacement);

					Vector3fAdd(&Displacement, &Joint->Position);

					Vector3fMultiply(&Displacement, Weight->Bias);

					Vector3fAdd(&FinalVertex, &Displacement);

					Vector3fSetNull(&Weight->Normal);
				}
			}

			Vector3fCopy(&VertexFinalPos[VerticesCount], &FinalVertex);
			Vector3fSetNull(&NormalFinalPos[VerticesCount]);
			Vector3fSetNull(&TangentFinalPos[VerticesCount]);
		}

		// Calculate the nornals
		for (TriangleCount = 0; TriangleCount < Mesh->TriangleCount ; TriangleCount++)
		{
			struct Vector3f v1, v2, Normal, Tangent;
			struct Coord2f st1, st2;
			float Coef;

			Triangle = &Mesh->Triangles[TriangleCount];

			// Normal part
			Vector3fSubtractEx(&v1, &VertexFinalPos[Triangle->Index[2]], &VertexFinalPos[Triangle->Index[0]]);
			Vector3fSubtractEx(&v2, &VertexFinalPos[Triangle->Index[1]], &VertexFinalPos[Triangle->Index[0]]);
			Vector3fCross(&v1, &v2, &Normal);

			Vector3fAdd(&NormalFinalPos[Triangle->Index[0]], &Normal);
			Vector3fAdd(&NormalFinalPos[Triangle->Index[1]], &Normal);
			Vector3fAdd(&NormalFinalPos[Triangle->Index[2]], &Normal);
			// End normal part

			// Tangent part (from "Mathematic for 3D programming" by Eric Lengyel)
			Coord2fSubEx(&st1, &Mesh->Vertices[Triangle->Index[2]].Coords, &Mesh->Vertices[Triangle->Index[0]].Coords);
			Coord2fSubEx(&st2, &Mesh->Vertices[Triangle->Index[1]].Coords, &Mesh->Vertices[Triangle->Index[0]].Coords);

			//	[v1.x  v1.y  v1.z]	=	[st1.s	st1.t][Tx		Ty		Tz]
			//	[v2.x  v2.y  v2.z]		[st2.s	st2.t][Bx		By		Bz]

			//	[Tx		Ty	   Tz]	=	1 / (st1.s * st2.t - st2.s * st1.t) * [st2.t -st1.t][v1.x v1.y v1.z]
			//	[Bx		By	   Bz]											  [-st2.s st1.s][v2.x v2.y v2.z]


			Coef = 1.0f / (st1.u * st2.v - st2.u * st1.v);

			Tangent.x = Coef * ((v1.x * st2.v) + (v2.x * -st1.v));
			Tangent.y = Coef * ((v1.y * st2.v) + (v2.y * -st1.v));
			Tangent.z = Coef * ((v1.z * st2.v) + (v2.z * -st1.v));

			Vector3fAdd(&TangentFinalPos[Triangle->Index[0]], &Tangent);
			Vector3fAdd(&TangentFinalPos[Triangle->Index[1]], &Tangent);
			Vector3fAdd(&TangentFinalPos[Triangle->Index[2]], &Tangent);
			// End tangent part
		}

		// Normalize normals and tangent
		for (VerticesCount = 0; VerticesCount < Mesh->VertCount; VerticesCount++)
		{
			Vector3fNormalize(&NormalFinalPos[VerticesCount]);
			Vector3fNormalize(&TangentFinalPos[VerticesCount]);
		}

		// Translating the normal orientation from object to joint space and store normals inside weights
		for (VerticesCount = 0; VerticesCount < Mesh->VertCount; VerticesCount++)
		{
			VertexCurrent = &Mesh->Vertices[VerticesCount];
			for (WeightCount = 0; WeightCount < VertexCurrent->Count; WeightCount++)
			{
				int32 Index = VertexCurrent->Start + WeightCount;

				if (Index >= 0 && Index < VertexCurrent->Count)
				{
					struct ModelWeight * Weight = &Mesh->Weights[Index];
					struct ModelJoint * Joint = &Model->Joints[Weight->Joint];
					struct Quaternion InvOrient;
					struct Vector3f JointSpaceNormal, JointSpaceTangent;

					QuaternionIdentity(&InvOrient);

					QuaternionCopy(&InvOrient, &Joint->Orient);

					QuaternionInverse(&InvOrient);

					// Normal
					QuaternionRotatePoint(&InvOrient, &NormalFinalPos[VerticesCount], &JointSpaceNormal);
					Vector3fAdd(&Weight->Normal, &JointSpaceNormal);

					// Tangent
					QuaternionRotatePoint(&InvOrient, &TangentFinalPos[VerticesCount], &JointSpaceTangent);
					Vector3fAdd(&Weight->Normal, &JointSpaceTangent);
				}
			}
		}

		// Normalize Weight normals
		for (WeightCount = 0; WeightCount < VertexCurrent->Count; WeightCount++)
		{
			int32 Index = VertexCurrent->Start + WeightCount;

			if (Index >= 0 && Index < VertexCurrent->Count)
			{
				struct ModelWeight * Weight = &Mesh->Weights[Index];
				Vector3fNormalize(&Weight->Normal);
				Vector3fNormalize(&Weight->Tangent);
			}
		}

		MemoryDeallocate(VertexFinalPos);
		MemoryDeallocate(NormalFinalPos);
		MemoryDeallocate(TangentFinalPos);
	}
}

void ModelGenerateVBO(struct ModelType * Model)
{
	struct ModelMesh * Mesh = NULL;
	uint32 i;

	for (i = 0 ; i < Model->MeshCount; i++)
	{
		Mesh = &Model->Meshes[i];

		DeviceExt()->glGenBuffersARB(1, &Model->VertexVBO[i]);
		DeviceExt()->glBindBufferARB(GL_ARRAY_BUFFER_ARB, Model->VertexVBO[i]);

		DeviceExt()->glGenBuffersARB(1, &Model->NormalVBO[i]);
		DeviceExt()->glBindBufferARB(GL_ARRAY_BUFFER_ARB, Model->NormalVBO[i]);

		DeviceExt()->glGenBuffersARB(1, &Model->TextureVBO[i]);
		DeviceExt()->glBindBufferARB(GL_ARRAY_BUFFER_ARB, Model->TextureVBO[i]);
		DeviceExt()->glBufferDataARB(GL_ARRAY_BUFFER_ARB, Mesh->VertCount * 2 * sizeof(float), Model->TextureArraySkin[i],
									 GL_STATIC_DRAW_ARB);

		DeviceExt()->glGenBuffersARB(1, &Model->ElementsVBO[i]);
		DeviceExt()->glBindBufferARB(GL_ARRAY_BUFFER_ARB, Model->ElementsVBO[i]);
		DeviceExt()->glBufferDataARB(GL_ARRAY_BUFFER_ARB, Mesh->TriangleCount * 3 *  sizeof(int32), Model->ElementsSkin[i],
									 GL_STATIC_DRAW_ARB);
	}

	DeviceExt()->glBindBufferARB(GL_ARRAY_BUFFER_ARB, 0);
}

void ModelGenerateSkeletons(struct ModelType * Model)
{
	uint32 i;

	for (i = 0; i < Model->Animation->FrameCount; i++)
	{
		ModelGenerateSkeletonsForFrame(Model, i);
	}
}

void ModelGenerateSkeletonsForFrame(struct ModelType * Model, uint32 FrameIndex)
{
	struct ModelAnimation	* Animation	= Model->Animation;
	float					* FrameInfo	= Animation->Frames[FrameIndex];
	struct ModelJoint		* Skeleton	= Animation->Joints[FrameIndex];
	uint32					  JointCounter;

	for (JointCounter = 0; JointCounter < Animation->JointCount; JointCounter++)
	{
		uint32				InfoPointer = Animation->Hierarchy[JointCounter].StartIndex;
		uint32				Flag		= Animation->Hierarchy[JointCounter].Flags;
		struct Vector3f		Translation;
		struct Quaternion	Rotation;

		// Init with Base Frame joint
		Vector3fCopy(&Translation, &Animation->BaseFrame[JointCounter].Position);
		QuaternionCopy(&Rotation, &Animation->BaseFrame[JointCounter].Orient);

		// Checkout HierarchyElement, for requiered transformation
		if (Flag & 0x01) // POSITION_UPDATE_X
		{
			Translation.x = FrameInfo[InfoPointer++];
		}

		if (Flag & 0x02) // POSITION_UPDATE_Y
		{
			Translation.y = FrameInfo[InfoPointer++];
		}

		if (Flag & 0x04) // POSITION_UPDATE_Z
		{
			Translation.z = FrameInfo[InfoPointer++];
		}

		if (Flag & 0x08) // ORIENTAT_UPDATE_X
		{
			Rotation.x = FrameInfo[InfoPointer++];
		}

		if (Flag & 0x10) // ORIENTAT_UPDATE_Y
		{
			Rotation.y = FrameInfo[InfoPointer++];
		}

		if (Flag & 0x20) // ORIENTAT_UPDATE_Z
		{
			Rotation.z = FrameInfo[InfoPointer++];
		}

		// Compute w for orientation
		QuaternionComputeW(&Rotation);

		Skeleton[JointCounter].Parent = Animation->Hierarchy[JointCounter].Parent;
		strcpy(Skeleton[JointCounter].Name, Animation->Hierarchy[JointCounter].Name);

		if (Skeleton[JointCounter].Parent < 0)
		{
			Vector3fCopy(&Skeleton[JointCounter].Position, &Translation);
			QuaternionCopy(&Skeleton[JointCounter].Orient, &Rotation);
		}
		else
		{
			struct ModelJoint * Parent = &Skeleton[Animation->Hierarchy[JointCounter].Parent];
			struct Vector3f RotatedPos;

			QuaternionRotatePoint(&Parent->Orient, &Translation, &RotatedPos);

			Vector3fAdd(&RotatedPos, &Parent->Position);
			Vector3fCopy(&Skeleton[JointCounter].Position, &RotatedPos);

			QuaternionMultQuaternion(&Parent->Orient, &Rotation, &Skeleton[JointCounter].Orient);
			QuaternionNormalize(&Skeleton[JointCounter].Orient);
		}

	}
}

// @TODO: review preparevertex

void ModelPrepareVertex(struct ModelType * Model, uint32 MeshIndex)
{
	struct  ModelMesh * CurMesh		= &Model->Meshes[MeshIndex];
	float * CurFloat				= Model->VertexArraySkin[MeshIndex];
	float * CurNormal				= Model->NormalArraySkin[MeshIndex];
	float * CurTangent				= Model->TangentArraySkin[MeshIndex];
	struct ModelVertex * CurVertex	= CurMesh->Vertices;

	uint32	i;

	for (i = 0; i < CurMesh->VertCount; i++, CurVertex++)
    {
		struct Vector3f FinalVertex;
		struct Vector3f FinalNormal;
		struct Vector3f FinalTangent;

		int32			WeightCounter; // int32 for avoiding warnings

		Vector3fSetNull(&FinalVertex);
		Vector3fSetNull(&FinalNormal);
		Vector3fSetNull(&FinalTangent);

		// Calculate final vertex to draw with weights
		for (WeightCounter = 0; WeightCounter < CurVertex->Count; WeightCounter++)
		{
			// assert((Mesh->Vertices[i].Start + WeightCounter) >= 0);
			// assert((Mesh->Vertices[i].Start + WeightCounter) < (int32)Mesh->WeightCount);

			struct ModelWeight * Weight = &CurMesh->Weights[CurVertex->Start + WeightCounter];
			struct ModelJoint * Joint = &Model->Joints[Weight->Joint];
			struct Vector3f Displacement;

			// Calculate transformed vertex for this weight
			QuaternionRotatePoint(&Joint->Orient, &Weight->Position, &Displacement);

			// The sum of all weight bias should be 1.0f
			Vector3fAdd(&Displacement, &Joint->Position);
			Vector3fMultiply(&Displacement, Weight->Bias);
			Vector3fAdd(&FinalVertex, &Displacement);

			QuaternionRotatePoint(&Joint->Orient, &Weight->Normal, &Displacement);
			Vector3fMultiply(&Displacement, Weight->Bias);
			Vector3fAdd(&FinalNormal, &Displacement);

			QuaternionRotatePoint(&Joint->Orient, &Weight->Tangent, &Displacement);
			Vector3fMultiply(&Displacement, Weight->Bias);
			Vector3fAdd(&FinalTangent, &Displacement);
		}

		Vector3fNormalize(&FinalNormal);
		Vector3fNormalize(&FinalTangent);

		*CurFloat++ = FinalVertex.x;
		*CurFloat++ = FinalVertex.y;
		*CurFloat++ = FinalVertex.z;

		*CurNormal++ = FinalNormal.x;
		*CurNormal++ = FinalNormal.y;
		*CurNormal++ = FinalNormal.z;

		*CurTangent++ = FinalTangent.x;
		*CurTangent++ = FinalTangent.y;
		*CurTangent++ = FinalTangent.z;
    }

	// Upload vertex array
	DeviceExt()->glBindBufferARB(GL_ARRAY_BUFFER_ARB, Model->VertexVBO[MeshIndex]);
	DeviceExt()->glBufferDataARB(GL_ARRAY_BUFFER_ARB, CurMesh->VertCount * 3 * sizeof(float),
								 Model->VertexArraySkin[MeshIndex], GL_DYNAMIC_DRAW_ARB);

	// Upload normal array
	DeviceExt()->glBindBufferARB(GL_ARRAY_BUFFER_ARB, Model->NormalVBO[MeshIndex]);
	DeviceExt()->glBufferDataARB(GL_ARRAY_BUFFER_ARB, CurMesh->VertCount * 3 * sizeof(float),
								 Model->NormalArraySkin[MeshIndex], GL_DYNAMIC_DRAW_ARB);
}

void ModelAnimate(struct ModelType * Model, uint32 FrameIndex, float Percent)
{
	struct ModelJoint * Joint = Model->Joints;
	struct ModelJoint * PreviousFrame = Model->Animation->Joints[FrameIndex];
	struct ModelJoint * NextFrame = Model->Animation->Joints[(FrameIndex + 1) % Model->Animation->FrameCount];
	uint32 i;

	for (i = 0 ; i < Model->Animation->JointCount; i++)
	{
		Vector3fSubtractEx(&Joint[i].Position, &NextFrame[i].Position, &PreviousFrame[i].Position);
		Vector3fMultiply(&Joint[i].Position, Percent);
		Vector3fAdd(&Joint[i].Position, &PreviousFrame[i].Position);

		QuaternionSlerp(&PreviousFrame[i].Orient, &NextFrame[i].Orient, Percent, &Joint[i].Orient);
	}
}

bool ModelCheckAnimation(struct ModelType * Model)
{
	if (Model && Model->Animation && Model->JointCount == Model->Animation->JointCount)
	{
		uint32 i;

		// Check only first animation joint
		for (i = 0; i < Model->JointCount; i++)
		{
			// Assert parents
			if (Model->Joints[i].Parent != Model->Animation->Joints[0][i].Parent)
				return false;

			// Assert names
			if (strcmp(Model->Joints[i].Name, Model->Animation->Joints[0][i].Name) != 0)
				return false;
		}

		return true;
	}

	return false;
}

void ModelUpdate(struct ModelType * Model, float ElapsedTime)
{
	uint32 i;

	if (Model->Animation != NULL)
	{
		Model->AnimCursor = (Model->AnimCursor + ElapsedTime * Model->Animation->FrameRate);

		if (Model->AnimCursor >= Model->Animation->FrameCount - 1)
		{
			Model->AnimCursor = 0.0f;
		}
		else
		{
			uint32 PreviousFrame = (uint32)Model->AnimCursor;
			float PercentProgression = (Model->AnimCursor - PreviousFrame);
			ModelAnimate(Model, PreviousFrame, PercentProgression);
		}
	}

	for (i = 0 ; i < Model->MeshCount; i++)
	{
		ModelPrepareVertex(Model, i);
	}
}

void ModelRenderSkin(struct ModelType * Model, uint32 MeshIndex)
{
	DeviceExt()->glActiveTextureARB(GL_TEXTURE2_ARB);

	if (Model->Meshes[MeshIndex].Material)
	{
		if (Model->Meshes[MeshIndex].Material->TextureList[MODEL_MATERIAL_SPECULAR].Id != 0)
		{
			if (Model->Meshes[MeshIndex].Material->TextureList[MODEL_MATERIAL_SPECULAR].Id != LastSpecularId)
			{
				glBindTexture(GL_TEXTURE_2D, Model->Meshes[MeshIndex].Material->TextureList[MODEL_MATERIAL_SPECULAR].Id);
			}
			LastSpecularId = Model->Meshes[MeshIndex].Material->TextureList[MODEL_MATERIAL_SPECULAR].Id;
		}
		else
		{
			glBindTexture(GL_TEXTURE_2D, 0);
		}

		DeviceExt()->glActiveTextureARB(GL_TEXTURE3_ARB);

		if (Model->Meshes[MeshIndex].Material->TextureList[MODEL_MATERIAL_BUMP].Id != 0)
		{
			if (Model->Meshes[MeshIndex].Material->TextureList[MODEL_MATERIAL_BUMP].Id != LastBumpId)
			{
				glBindTexture(GL_TEXTURE_2D, Model->Meshes[MeshIndex].Material->TextureList[MODEL_MATERIAL_BUMP].Id);
			}
			LastBumpId = Model->Meshes[MeshIndex].Material->TextureList[MODEL_MATERIAL_BUMP].Id;
		}
		else
		{
			glBindTexture(GL_TEXTURE_2D, 0);
		}

		DeviceExt()->glActiveTextureARB(GL_TEXTURE1_ARB);

		if (Model->Meshes[MeshIndex].Material->TextureList[MODEL_MATERIAL_DIFFUSE].Id != 0)
		{
			if (Model->Meshes[MeshIndex].Material->TextureList[MODEL_MATERIAL_DIFFUSE].Id != LastDiffuseId)
			{
				glBindTexture(GL_TEXTURE_2D, Model->Meshes[MeshIndex].Material->TextureList[MODEL_MATERIAL_DIFFUSE].Id);
			}
			LastDiffuseId = Model->Meshes[MeshIndex].Material->TextureList[MODEL_MATERIAL_DIFFUSE].Id;
		}
		else
		{
			glBindTexture(GL_TEXTURE_2D, 0);
		}
	}


	glVertexPointer (3, GL_FLOAT, 0, Model->VertexArraySkin[MeshIndex]);
	glNormalPointer(GL_FLOAT,0, Model->NormalArraySkin[MeshIndex]);
	glTexCoordPointer(2,GL_FLOAT,0,Model->TextureArraySkin[MeshIndex]);

	DeviceExt()->glBindBufferARB(GL_ARRAY_BUFFER_ARB,0);

	DeviceExt()->glVertexAttribPointerARB(Model->TangentLoc, 3, GL_FLOAT, GL_FALSE, 0, Model->TangentArraySkin[MeshIndex]);

	glDrawElements(GL_TRIANGLES, Model->Meshes[MeshIndex].TriangleCount * 3 , GL_UNSIGNED_INT, Model->ElementsSkin[MeshIndex]);

	// DeviceExt()->glBindBufferARB(GL_ARRAY_BUFFER_ARB,0);

	DeviceExt()->glActiveTextureARB(GL_TEXTURE0_ARB);



/*
	DeviceExt()->glBindBufferARB(GL_ARRAY_BUFFER_ARB, Model->VertexVBO[MeshIndex]);
	glVertexPointer(3, GL_FLOAT, 0, 0);

	DeviceExt()->glBindBufferARB(GL_ARRAY_BUFFER_ARB, Model->NormalVBO[MeshIndex]);
	glNormalPointer(GL_FLOAT, 0, 0);

	DeviceExt()->glBindBufferARB(GL_ARRAY_BUFFER_ARB, Model->TextureVBO[MeshIndex]);
	glTexCoordPointer(2, GL_FLOAT, 0, 0);

	DeviceExt()->glVertexAttribPointerARB(Model->TangentLoc, 3, GL_FLOAT, GL_FALSE, 0, Model->TangentArraySkin[MeshIndex]);

	DeviceExt()->glBindBufferARB(GL_ELEMENT_ARRAY_BUFFER_ARB, Model->ElementsVBO[MeshIndex]);

	glDrawElements(GL_TRIANGLES, Model->Meshes[MeshIndex].TriangleCount * 3, GL_UNSIGNED_INT, 0);

	DeviceExt()->glActiveTextureARB(GL_TEXTURE0);
*/


	/*
	struct ModelMesh * CurrentMesh = &Model->Meshes[MeshIndex];
	float * Vertex = Model->VertexArraySkin[MeshIndex];
	uint32 i;

	glColor3f(0.0f, 1.0f, 0.0f);
	glBegin(GL_TRIANGLES);

	for (i = 0; i < CurrentMesh->VertCount; i++)
	{
		uint32 Id = i * 3;
		glVertex3f(Vertex[Id], Vertex[Id + 1], Vertex[Id + 2]);
	}

	glEnd();
	*/
}

void ModelRenderNormals(struct ModelType * Model, uint32 MeshIndex)
{
	struct ModelMesh * CurrentMesh = &Model->Meshes[MeshIndex];
	float * Vertex = Model->VertexArraySkin[MeshIndex];
	float * Normal = Model->NormalArraySkin[MeshIndex];
	uint32 i;

	glColor3f(0.0f, 1.0f, 0.0f);
	glBegin(GL_LINES);

	for (i = 0; i < CurrentMesh->VertCount; i++)
	{
		uint32 Id = i * 3;
		glVertex3f(Vertex[Id], Vertex[Id + 1], Vertex[Id + 2]);
		glVertex3f(Vertex[Id] + Normal[Id], Vertex[Id + 1] + Normal[Id + 1], Vertex[Id + 2] + Normal[Id + 2]);
	}

	glEnd();
}

void ModelRenderTangents(struct ModelType * Model, uint32 MeshIndex)
{
	struct ModelMesh * CurrentMesh = &Model->Meshes[MeshIndex];
	float * Vertex = Model->VertexArraySkin[MeshIndex];
	float * Tangent = Model->TangentArraySkin[MeshIndex];
	uint32 i;

	glColor3f(0.0f, 0.0f, 1.0f);
	glBegin(GL_LINES);

	for (i = 0; i < CurrentMesh->VertCount; i++)
	{
		uint32 Id = i * 3;
		glVertex3f(Vertex[Id], Vertex[Id + 1], Vertex[Id + 2]);
		glVertex3f(Vertex[Id] + Tangent[Id], Vertex[Id + 1] + Tangent[Id + 1], Vertex[Id + 2] + Tangent[Id + 2]);
	}

	glEnd();
}

void ModelRenderJoints(struct ModelType * Model)
{
	uint32 i;

	glPointSize(5.0f);
	glColor3f(1.0f, 0.0f, 0.0f);
	glBegin(GL_POINTS);

	for (i = 0; i < Model->JointCount; ++i)
		glVertex3f(Model->Joints[i].Position.x, Model->Joints[i].Position.y, Model->Joints[i].Position.z);

	glEnd();
	glPointSize(1.0f);

	glColor3f(0.0f, 1.0f, 0.0f);
	glBegin(GL_LINES);

	for (i = 0; i < Model->JointCount; ++i)
	{
		if (Model->Joints[i].Parent != -1)
		{
			struct ModelJoint * Parent = &Model->Joints[Model->Joints[i].Parent];

			glVertex3f(Parent->Position.x, Parent->Position.y, Parent->Position.z);
			glVertex3f(Model->Joints[i].Position.x, Model->Joints[i].Position.y, Model->Joints[i].Position.z);
		}
	}

	glEnd();
}

void ModelRender(struct ModelType * Model)
{
	uint32 i;

	for (i = 0; i < Model->MeshCount; i++)
	{
		ModelRenderSkin(Model, i);
		//ModelRenderNormals(Model, i);
		//ModelRenderTangents(Model, i);
	}

	//ModelRenderJoints(Model);
}
