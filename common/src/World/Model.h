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

#ifndef WORLD_MODEL_H
#define WORLD_MODEL_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Vector.h>
#include <Math/Geometry/Quaternion.h>
#include <Math/Geometry/Bounding/Box.h>

#include <World/Build.h>
#include <World/Entity.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#if 0

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct ModelJoint
{
	char					Name[0x40];
	int32					Parent;
	int32 *					Children;
	struct Vector3f			Position;
	struct Quaternion		Orient;
};

struct ModelJointInfo					//< Hierarchy Element
{
	char					Name[0x40];
	int32					Parent;
	int32					Flags;
	int32					StartIndex;
};

struct ModelVertex
{
	struct Coord2f			Coords;		//< Coordinates of vertex
	int32					Start;		//< Start weight
	int32					Count;		//< Weight count
};

struct ModelWeight
{
	int32					Joint;		//< Index of the bone to which this weight refers
	float					Bias;		//< Weight value
	struct Vector3f			Position;	//<	Relative position of this weight
	struct Vector3f			Normal;		//< Normal of position
	struct Vector3f			Tangent;	//< Tangent of position
};

struct ModelTriangle
{
	int32					Index[3];
};

struct ModelMaterial
{
	char					FileName[MODEL_MATERIAL_SIZE][0xFF];
	struct Texture			TextureList[MODEL_MATERIAL_SIZE];
};

struct ModelMesh
{
	struct ModelVertex *	Vertices;
	uint32					VertCount;

	struct ModelTriangle *	Triangles;
	uint32					TriangleCount;

	struct ModelWeight *	Weights;
	uint32					WeightCount;

	char					Shader[0xFF];
	struct ModelMaterial *	Material;
};

struct ModelAnimation
{
	struct ModelJoint **	Joints;
	uint32					JointCount;

	struct ModelJoint *		BaseFrame;
	uint32					BaseFrameCount;
	uint32					FrameCount;
	uint32					FrameRate;

	float **				Frames;

	struct ModelJointInfo *	Hierarchy;
	uint32					HierarchyCount;

	struct BoundingBox *	Boxes;
	uint32					BoxesCount;

	uint32					AnimatedComponents;
};

struct ModelType
{
	char					AnimationName[0xFF];
	struct ModelAnimation *	Animation;
	float					AnimCursor;

	struct ModelJoint *		Joints;
	uint32					JointCount;

	char					MeshName[0xFF];
	struct ModelMesh *		Meshes;
	uint32					MeshCount;

	// Double pointer (each mesh has it's own vertex/element array)
	int32 **				ElementsSkin;
	float **				VertexArraySkin;
	float **				NormalArraySkin;
	float **				TangentArraySkin;
	float **				TextureArraySkin;

	// OpenGL VBOs
	uint32 *				ElementsVBO;
	uint32 *				VertexVBO;
	uint32 *				NormalVBO;
	uint32 *				TextureVBO;

	int32					TangentLoc;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

struct ModelType * ModelCreate();

void ModelDestroy(struct ModelType * Model);

bool ModelLoad(struct ModelType * Model, char * MeshPath, char * AnimationPath);

void ModelUpdate(struct ModelType * Model, float ElapsedTime);

#endif

////////////////////////////////////////////////////////////
/// Get model factory instance
////////////////////////////////////////////////////////////
struct EntityFactoryType * ModelFactoryGet();

#endif // WORLD_MODEL_H
