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

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Scene/ModelLoader.h>
#include <System/IOHelper.h>
#include <System/Memory/General.h>
#include <Graphics/TextureLoader.h>
#include <Graphics/TextureManager.h>

////////////////////////////////////////////////////////////
// Notes:
//	This loader is designed to read form a file, it needs
//	the implementation to load also from memory (from pak).
//
//	Also currently it has md5 format implemented, this have
//	to be changed by our own binary format (making its
//	respectives exporters and importers).
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define LOADER_BUFFER_SIZE		1024
#define LOADER_MODEL_VERSION	10

////////////////////////////////////////////////////////////
// Internal data
////////////////////////////////////////////////////////////
FILE *		LoaderFile = NULL;
char		LoaderBuffer[LOADER_BUFFER_SIZE];
const char* MODEL_MATERIAL_EXT[MODEL_MATERIAL_SIZE] = { "t", "d", "s",
														"n", "h", "b" };

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

bool ModelReadVersion()
{
	int32 Version;

	while (sscanf(LoaderBuffer, " MD5Version %d", &Version) != 1)
	{
		fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
	}

	if (Version != LOADER_MODEL_VERSION)
	{
		// Invalid version
		printf("ModelLoader: MD5 version (%d) is not supported.\n", Version);
		return false;
	}

	return true;
}

bool ModelReadCommandLine()
{
	char CommandLine[LOADER_BUFFER_SIZE];

	while (sscanf(LoaderBuffer, " commandline %s", CommandLine) != 1)
	{
		fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
	}

#	if COMPILE_TYPE == DEBUG_MODE
		printf("ModelLoader: Command line is: %s.\n", CommandLine);
#	endif
	
	return true;
}

bool AnimationReadFrameCount(struct ModelAnimation * Animation)
{
	uint32 i;

	while (sscanf(LoaderBuffer, " numFrames %d", &Animation->FrameCount) != 1)
	{
		fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
	}

	if (Animation->FrameCount == 0)
	{
		// Invalid number of frames
		printf("ModelLoader: Invalid number of frames (%d).\n", Animation->FrameCount);
		return false;
	}

#	if COMPILE_TYPE == DEBUG_MODE
		printf("ModelLoader: Found %d numFrames declaration, allocating memory.\n", Animation->FrameCount);
#	endif

	Animation->Joints = (struct ModelJoint**)MemoryAllocate(sizeof(struct ModelJoint*) * Animation->FrameCount);

	//Also allocate space for bounding boxes
	Animation->BoxesCount = Animation->FrameCount;
	Animation->Boxes = (struct BoundingBox*)MemoryAllocate(sizeof(struct BoundingBox) * Animation->BoxesCount);
	
	for (i = 0; i < Animation->BoxesCount; i++)
	{
		BoundingBoxSetNull(&Animation->Boxes[i]);
	}

	return true;
}

bool AnimationReadJointCount(struct ModelAnimation * Animation)
{
	uint32 i;

	while (sscanf(LoaderBuffer, " numJoints %d", &Animation->JointCount) != 1)
	{
		fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
	}

	if (Animation->JointCount == 0)
	{
		// Invalid number of joints
		printf("ModelLoader: Invalid number of joints (%d).\n", Animation->JointCount);
		return false;
	}

#	if COMPILE_TYPE == DEBUG_MODE
		printf("ModelLoader: Found %d joints declaration, allocating memory.\n", Animation->JointCount);
#	endif
	
	for (i = 0; i < Animation->FrameCount; i++)
	{
		Animation->Joints[i] = (struct ModelJoint*)MemoryAllocate(sizeof(struct ModelJoint) * Animation->JointCount);
	}
	
	Animation->HierarchyCount = Animation->JointCount;
	Animation->Hierarchy = (struct ModelJointInfo*)MemoryAllocate(sizeof(struct ModelJointInfo) * Animation->HierarchyCount);

	Animation->BaseFrameCount = Animation->JointCount;
	Animation->BaseFrame = (struct ModelJoint*)MemoryAllocate(sizeof(struct ModelJoint) * Animation->BaseFrameCount);

	return true;
}

bool AnimationReadFrameRate(struct ModelAnimation * Animation)
{
	while (sscanf(LoaderBuffer, " frameRate %d", &Animation->FrameRate) != 1)
	{
		fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
	}

	if (Animation->FrameRate == 0)
	{
		// Invalid frame rate
		printf("ModelLoader: Invalid frame rate (%d).\n", Animation->FrameRate);
		return false;
	}

#	if COMPILE_TYPE == DEBUG_MODE
		printf("ModelLoader: Found %d frameRate declaration.\n", Animation->FrameRate);
#	endif
	
	return true;
}

bool AnimationReadAnimatedComponents(struct ModelAnimation * Animation)
{
	uint32 i;

	while (sscanf(LoaderBuffer, " numAnimatedComponents %d", &Animation->AnimatedComponents) != 1)
	{
		fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
	}

	if (Animation->AnimatedComponents == 0)
	{
		// Invalid animated components
		printf("ModelLoader: Invalid number of animated components (%d).\n", Animation->AnimatedComponents);
		return false;
	}

#	if COMPILE_TYPE == DEBUG_MODE
		printf("ModelLoader: Found %d numAnimatedComponents declaration.\n", Animation->AnimatedComponents);
#	endif

	Animation->Frames = (float**)MemoryAllocate(sizeof(float*) * Animation->FrameCount);

	for (i = 0; i < Animation->FrameCount; i++)
	{
		Animation->Frames[i] = (float*)MemoryAllocate(sizeof(float) * Animation->AnimatedComponents);
	}

	return true;
}

bool AnimationReadHierarchy(struct ModelAnimation * Animation)
{
	uint32 i;

	while (strncmp(LoaderBuffer, "hierarchy {", 8) != 0)
	{
		fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
	}
	
	for (i = 0; i < Animation->HierarchyCount; i++)
	{
		fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
		sscanf(LoaderBuffer, " %s %d %d %d",
			   Animation->Hierarchy[i].Name, 
			  &Animation->Hierarchy[i].Parent, 
			  &Animation->Hierarchy[i].Flags,
			  &Animation->Hierarchy[i].StartIndex );
		
		// Remove '"' characters
		strcpy(Animation->Hierarchy[i].Name, &Animation->Hierarchy[i].Name[1]);
		Animation->Hierarchy[i].Name[strlen(Animation->Hierarchy[i].Name) - 1] = NULLCHAR;

#		if COMPILE_TYPE == DEBUG_MODE
			printf("ModelLoader: Hierarchy Element (%s) Parent (%d) Flags (%d) StartIndex (%d).\n",
					Animation->Hierarchy[i].Name,
					Animation->Hierarchy[i].Parent,
					Animation->Hierarchy[i].Flags,
					Animation->Hierarchy[i].StartIndex);
#		endif
	}

	return true;
}

bool AnimationReadBounds(struct ModelAnimation * Animation)
{
	uint32 i;

	while (strncmp(LoaderBuffer, "bounds {", 8) != 0)
	{
		fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
	}

	for (i = 0; i < Animation->BoxesCount ; i++)
	{
		fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
		sscanf(LoaderBuffer, " ( %f %f %f ) ( %f %f %f ) ",
			  &Animation->Boxes[i].Bounds[0].x,
			  &Animation->Boxes[i].Bounds[0].y,
			  &Animation->Boxes[i].Bounds[0].z,
   			  &Animation->Boxes[i].Bounds[1].x,
			  &Animation->Boxes[i].Bounds[1].y,
			  &Animation->Boxes[i].Bounds[1].z);

#		if COMPILE_TYPE == DEBUG_MODE
		printf("ModelLoader: Bound Element: Min (%.2f, %.2f, %.2f) Max (%.2f, %.2f, %.2f).\n",
					Animation->Boxes[i].Bounds[0].x,
					Animation->Boxes[i].Bounds[0].y,
					Animation->Boxes[i].Bounds[0].z,
   					Animation->Boxes[i].Bounds[1].x,
					Animation->Boxes[i].Bounds[1].y,
					Animation->Boxes[i].Bounds[1].z);
#		endif
	}
	
	return true;
}

bool AnimationReadBaseFrame(struct ModelAnimation * Animation)
{
	uint32 i;

	while (strncmp(LoaderBuffer, "baseframe {", 8) != 0)
	{
		fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
	}

	for (i = 0 ; i < Animation->BaseFrameCount; i++)
	{
		QuaternionIdentity(&Animation->BaseFrame[i].Orient);

		fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
		if (sscanf(LoaderBuffer, " ( %f %f %f ) ( %f %f %f )",
			  &Animation->BaseFrame[i].Position.x,
			  &Animation->BaseFrame[i].Position.y,
			  &Animation->BaseFrame[i].Position.z,
			  &Animation->BaseFrame[i].Orient.x,
			  &Animation->BaseFrame[i].Orient.y,
			  &Animation->BaseFrame[i].Orient.z ) == 6)
		{
			QuaternionComputeW(&Animation->BaseFrame[i].Orient);

#			if COMPILE_TYPE == DEBUG_MODE
				printf("ModelLoader: Base Frame Element: Position (%.2f, %.2f, %.2f) Orient (%.2f, %.2f, %.2f, %.2f).\n",
						Animation->BaseFrame[i].Position.x,
						Animation->BaseFrame[i].Position.y,
						Animation->BaseFrame[i].Position.z,
						Animation->BaseFrame[i].Orient.x,
						Animation->BaseFrame[i].Orient.y,
						Animation->BaseFrame[i].Orient.z,
						Animation->BaseFrame[i].Orient.w);
#			endif
		}
	}

	return true;
}

bool AnimationReadFrames(struct ModelAnimation * Animation)
{
	uint32 i, j;

	for (i = 0; i < Animation->FrameCount; i++)
	{
		float * CurrentFrame = Animation->Frames[i];

#		if COMPILE_TYPE == DEBUG_MODE
			printf("ModelLoader: Current Frame Address (%d) Frame (%d/%d)\n", CurrentFrame, i, Animation->FrameCount);
#		endif
		
		while (strncmp(LoaderBuffer, "frame ", 5) != 0)
		{
			fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
		}

#		if COMPILE_TYPE == DEBUG_MODE
		printf("ModelLoader: Animated components (%d):\n", Animation->AnimatedComponents);
#		endif

		for (j = 0; j < Animation->AnimatedComponents; j++)
		{
			fscanf(LoaderFile, "%f", &CurrentFrame[j]);

#			if COMPILE_TYPE == DEBUG_MODE
				printf("(%.2f) ", CurrentFrame[j]);
#			endif
		}

#		if COMPILE_TYPE == DEBUG_MODE
			printf("\n");
#		endif

		while (strncmp(LoaderBuffer, "} ", 1) != 0)
		{
			fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
		}
	}

	return true;
}

bool ModelLoadAnim(struct ModelType * Model, char * Filename)
{
	bool Result;

	if (!fopen(&LoaderFile, Filename, "rb"))
	{
		// Couldn't open the file
		return false;
	}

	Result = (ModelReadVersion() && ModelReadCommandLine()		&& // Common model file header
			  AnimationReadFrameCount(Model->Animation)			&&
			  AnimationReadJointCount(Model->Animation)			&&
			  AnimationReadFrameRate(Model->Animation)			&&
			  AnimationReadAnimatedComponents(Model->Animation) &&
			  AnimationReadHierarchy(Model->Animation)			&&
			  AnimationReadBounds(Model->Animation)				&&
			  AnimationReadBaseFrame(Model->Animation)			&&
			  AnimationReadFrames(Model->Animation)
			 );

	fclose(LoaderFile);
	
	return Result;
}


bool ModelReadJointCount(struct ModelType * Model)
{	
	while (sscanf(LoaderBuffer, " numJoints %d", &Model->JointCount) != 1)
	{
		fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
	}

	if (Model->JointCount == 0)
	{
		// Invalid number of joints
		printf("ModelLoader: Invalid number of joints (%d).\n", Model->JointCount);
		return false;
	}

#	if COMPILE_TYPE == DEBUG_MODE
		printf("ModelLoader: Found %d joints declaration, allocating memory.\n", Model->JointCount);
#	endif

	Model->Joints = (struct ModelJoint*)MemoryAllocate(sizeof(struct ModelJoint) * Model->JointCount);
	
	return true;
}

bool ModelReadMeshCount(struct ModelType * Model)
{
	while (sscanf(LoaderBuffer, " numMeshes %d", &Model->MeshCount) != 1)
	{
		fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
	}
	
	if (Model->MeshCount == 0)
	{
		// Invalid number of meshes
		printf("ModelLoader: Invalid number of meshes (%d).\n", Model->MeshCount);
		return false;
	}

#	if COMPILE_TYPE == DEBUG_MODE
		printf("ModelLoader: Found %d meshes declaration, allocating memory.\n", Model->MeshCount);
#	endif
	
	// Perform memory allocation
	Model->Meshes			= (struct ModelMesh*)MemoryAllocate(sizeof(struct ModelMesh) * Model->MeshCount);
	
	Model->ElementsSkin		= (int32**)MemoryAllocate(sizeof(int32*) * Model->MeshCount);
	Model->VertexArraySkin  = (float**)MemoryAllocate(sizeof(float*) * Model->MeshCount);
	Model->NormalArraySkin  = (float**)MemoryAllocate(sizeof(float*) * Model->MeshCount);
	Model->TangentArraySkin = (float**)MemoryAllocate(sizeof(float*) * Model->MeshCount);
	Model->TextureArraySkin	= (float**)MemoryAllocate(sizeof(float*) * Model->MeshCount);

	Model->VertexVBO		= (uint32*)MemoryAllocate(sizeof(uint32) * Model->MeshCount);
	Model->NormalVBO		= (uint32*)MemoryAllocate(sizeof(uint32) * Model->MeshCount);
	Model->TextureVBO		= (uint32*)MemoryAllocate(sizeof(uint32) * Model->MeshCount);
	Model->ElementsVBO		= (uint32*)MemoryAllocate(sizeof(uint32) * Model->MeshCount);

	return true;
}

bool ModelReadJoints(struct ModelType * Model)
{
	uint32 i;

	while (strncmp(LoaderBuffer, "joints {", 8) != 0)
	{
		fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
	}

	for (i = 0; i < Model->JointCount; i++)
	{
		QuaternionIdentity(&Model->Joints[i].Orient);

		fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);

		sscanf(LoaderBuffer, "%s %d ( %f %f %f ) ( %f %f %f )",
			   Model->Joints[i].Name,
			  &Model->Joints[i].Parent,
			  &Model->Joints[i].Position.x,
			  &Model->Joints[i].Position.y,
			  &Model->Joints[i].Position.z,
			  &Model->Joints[i].Orient.x,
			  &Model->Joints[i].Orient.y,
			  &Model->Joints[i].Orient.z );

		QuaternionComputeW(&Model->Joints[i].Orient);

		// Remove '"' characters
		strcpy(Model->Joints[i].Name, &Model->Joints[i].Name[1]);
		Model->Joints[i].Name[strlen(Model->Joints[i].Name) - 1] = NULLCHAR;

#		if COMPILE_TYPE == DEBUG_MODE
			printf("ModelLoader: Joint Element (%s): Position (%.2f, %.2f, %.2f) Orient (%.2f, %.2f, %.2f, %.2f).\n",
					Model->Joints[i].Name,
					Model->Joints[i].Position.x,
					Model->Joints[i].Position.y,
					Model->Joints[i].Position.z,
					Model->Joints[i].Orient.x,
					Model->Joints[i].Orient.y,
					Model->Joints[i].Orient.z,
					Model->Joints[i].Orient.w);
#		endif
	}

	return true;
}


bool ModelReadMeshes(struct ModelType * Model)
{
	uint32 i, j;

	for (i = 0; i < Model->MeshCount; i++)
	{
		struct ModelMesh * Mesh = &Model->Meshes[i];

		while (strncmp(LoaderBuffer, "mesh {", 6) != 0)
		{
			fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
		}

		// Read shader name
		while (sscanf(LoaderBuffer, " shader \"%s\" ", Mesh->Shader) != 1)
		{
			fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
		}

		Mesh->Shader[strlen(Mesh->Shader) - 1] = NULLCHAR;

#		if COMPILE_TYPE == DEBUG_MODE
			printf("ModelLoader: Mesh (%d) Shader (%s).\n", i, Mesh->Shader);
#		endif

		// Read vertices
		while (sscanf(LoaderBuffer, " numverts %d", &Mesh->VertCount) != 1)
		{
			fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
		}

		Mesh->Vertices = (struct ModelVertex*)MemoryAllocate(sizeof(struct ModelVertex) * Mesh->VertCount);

		for (j = 0; j < Mesh->VertCount; )
		{
			int32 VertIndex = 0;
			int32 Result = sscanf(LoaderBuffer, " vert %d ( %f %f ) %d %d",
								 &VertIndex,
								 &Mesh->Vertices[j].Coords.u,
								 &Mesh->Vertices[j].Coords.v,
								 &Mesh->Vertices[j].Start,
								 &Mesh->Vertices[j].Count);

			fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
			
			if (Result != 0)
			{
				j++;
			}
		}

		// Read triangles
		while (sscanf(LoaderBuffer, " numtris %d", &Mesh->TriangleCount) != 1)
		{
			fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
		}

		Mesh->Triangles = (struct ModelTriangle*)MemoryAllocate(sizeof(struct ModelTriangle) * Mesh->TriangleCount);

		for (j = 0; j < Mesh->TriangleCount; )
		{
			int32 TriIndex = 0;
			int32 Result = sscanf(LoaderBuffer, " tri %d %d %d %d",
								 &TriIndex,
								 &Mesh->Triangles[j].Index[0], 
								 &Mesh->Triangles[j].Index[1],
								 &Mesh->Triangles[j].Index[2] );
		
			fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
			
			if (Result != 0)
			{
				j++;
			}
		}

		// Read weights
		while (sscanf(LoaderBuffer, " numweights %d", &Mesh->WeightCount) != 1)
		{
			fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
		}

		Mesh->Weights = (struct ModelWeight*)MemoryAllocate(sizeof(struct ModelWeight) * Mesh->WeightCount);

		for (j = 0; j < Mesh->WeightCount; )
		{
			int32 WeightIndex = 0;
			int32 Result = sscanf(LoaderBuffer, " weight %d %d %f ( %f %f %f )",
								 &WeightIndex,
								 &Mesh->Weights[j].Joint,
								 &Mesh->Weights[j].Bias,
								 &Mesh->Weights[j].Position.x,
								 &Mesh->Weights[j].Position.y,
								 &Mesh->Weights[j].Position.z );
			
			if (Result != 0)
			{
				j++;
			}
		
			fgets(LoaderBuffer, sizeof(LoaderBuffer), LoaderFile);
		}
	}

	for (i = 0; i < Model->MeshCount; i++)
	{
		struct ModelMesh * Mesh = &Model->Meshes[i];

		Model->ElementsSkin[i]		= (int32*)MemoryAllocate(sizeof(int32) * Mesh->TriangleCount * 3);
		Model->VertexArraySkin[i]	= (float*)MemoryAllocate(sizeof(float) * Mesh->VertCount * 3);
		Model->NormalArraySkin[i]	= (float*)MemoryAllocate(sizeof(float) * Mesh->VertCount * 3);
		Model->TangentArraySkin[i]	= (float*)MemoryAllocate(sizeof(float) * Mesh->VertCount * 3);
		Model->TextureArraySkin[i]	= (float*)MemoryAllocate(sizeof(float) * Mesh->VertCount * 2);
	}

	// Put elements inside elements array
	for (i = 0; i < Model->MeshCount; i++)
	{
		struct ModelMesh * Mesh = &Model->Meshes[i];

		for (j = 0; j < Mesh->TriangleCount; j++)
		{
			uint32 ElementIndex = j * 3;

			Model->ElementsSkin[i][ElementIndex]		= Mesh->Triangles[j].Index[0];
			Model->ElementsSkin[i][ElementIndex + 1]	= Mesh->Triangles[j].Index[1];
			Model->ElementsSkin[i][ElementIndex + 2]	= Mesh->Triangles[j].Index[2];
		}
	}

	// Put texture coordinates in the array
	for (i = 0; i < Model->MeshCount; i++)
	{
		struct ModelMesh * Mesh = &Model->Meshes[i];

		for (j = 0; j < Mesh->VertCount; j++)
		{
			uint32 TextureIndex = j * 2;

			Model->TextureArraySkin[i][TextureIndex]		= Mesh->Vertices[j].Coords.u;
			Model->TextureArraySkin[i][TextureIndex + 1]	= Mesh->Vertices[j].Coords.v;
		}
	}

	return true;
}

bool ModelLoadMesh(struct ModelType * Model, char * Filename)
{
	bool Result;

	if (!fopen(&LoaderFile, Filename, "rb"))
	{
		// Couldn't open the file
		return false;
	}

	Result = (ModelReadVersion()			&&
			  ModelReadCommandLine()		&& // Common model file header
			  ModelReadJointCount(Model)	&&
			  ModelReadMeshCount(Model)		&&
			  ModelReadJoints(Model)		&&
			  ModelReadMeshes(Model)		 );

	fclose(LoaderFile);

	return Result;
}

bool ModelLoadShaders(struct ModelType * Model)
{
	struct ModelMesh * Mesh = NULL;
	uint32 i;

	for (i = 0; i < Model->MeshCount; i++)
	{
		Mesh = &Model->Meshes[i];

		Mesh->Material = (struct ModelMaterial*)MemoryAllocate(sizeof(struct ModelMaterial));


		if (Mesh->Material == NULL)
		{
			// error: invalid material
			return false;
		}
		else
		{
			uint32 i;

			for (i = 0; i < MODEL_MATERIAL_SIZE; i++)
			{
				sprintf(Mesh->Material->FileName[i], "%s-%s.%s", Mesh->Shader, MODEL_MATERIAL_EXT[i], "png");

				if (!(TextureLoadFromFile(Mesh->Material->FileName[i], &Mesh->Material->TextureList[i]) &&
					TextureCreate(&Mesh->Material->TextureList[i], false, false)))
				{
					// Set texture to null
					Mesh->Material->TextureList[i].Id = 0;
					Mesh->Material->TextureList[i].Target = 0;
					Mesh->Material->TextureList[i].Height = 0;
					Mesh->Material->TextureList[i].Width = 0;
					Mesh->Material->TextureList[i].TextureHeight = 0;
					Mesh->Material->TextureList[i].TextureWidth = 0;
					Mesh->Material->TextureList[i].Pixels = NULL;
				}
			}
		}
	}

	return true;
}
