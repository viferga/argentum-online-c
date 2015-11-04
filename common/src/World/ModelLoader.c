/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//  A cross-platform mmorpg which keeps the original essence of
//  Argentum Online created by Pablo Ignacio Marquez (Gulfas Morgolock),
//  as combats, magics, guilds, although it has new implementations such as
//  3D graphics engine, new gameplay, and a better performance, among others.
//
//  Copyright (C) 2009-2015 Vicente Ferrer Garcia (Parra) - vic798@gmail.com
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
#include <World/ModelLoader.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
static const uint8 ModelHeaderIdentifier[16] =
{
    0x49, 0x4E, 0x54, 0x45,
    0x52, 0x51, 0x55, 0x41,
    0x4B, 0x45, 0x4D, 0x4F,
    0x44, 0x45, 0x4C, 0x00
};

static const uinteger ModelHeaderVersionIdentifier = 2;

enum
{
    MODEL_ATTRIBUTE_POSITION        = 0x00,
    MODEL_ATTRIBUTE_TEXCOORD        = 0x01,
    MODEL_ATTRIBUTE_NORMAL          = 0x02,
    MODEL_ATTRIBUTE_TANGENT         = 0x03,
    MODEL_ATTRIBUTE_BLENDINDEXES    = 0x04,
    MODEL_ATTRIBUTE_BLENDWEIGHTS    = 0x05,
    MODEL_ATTRIBUTE_COLOR           = 0x06,
    MODEL_ATTRIBUTE_CUSTOM          = 0x10
};

enum
{
    MODEL_STORAGE_TYPE_BYTE         = 0x00,
    MODEL_STORAGE_TYPE_UBYTE        = 0x01,
    MODEL_STORAGE_TYPE_SHORT        = 0x02,
    MODEL_STORAGE_TYPE_USHORT       = 0x03,
    MODEL_STORAGE_TYPE_INT          = 0x04,
    MODEL_STORAGE_TYPE_UINT         = 0x05,
    MODEL_STORAGE_TYPE_HALF         = 0x06,
    MODEL_STORAGE_TYPE_FLOAT        = 0x07,
    MODEL_STORAGE_TYPE_DOUBLE       = 0x08
};

enum
{
    MODEL_ANIMATION_FLAG_LOOP		= 1 << 0
};

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct ModelResourceHeaderType
{
    uint8 HeaderIdentifier[16];
    uinteger Version;
    uinteger FileSize;
    uinteger Flags;
    uinteger TextureSize, TextureOffset;
    uinteger MeshSize, MeshOffset;
    uinteger VertexArraySize, VertexSize, VertexArrayOffset;
    uinteger TriangleSize, TriangleOffset, AdjacencyOffset;
    uinteger JointSize, JointOffset;
    uinteger PoseSize, PoseOffset;
    uinteger AnimSize, AnimOffset;
    uinteger FrameSize, FrameChannelSize, FrameOffset, BoundOffset;
    uinteger CommentSize, CommentOffset;
    uinteger ExtensionSize, ExtensionOffset;
};

struct ModelResourceMeshType
{
    uinteger Name;
    uinteger Material;
    uinteger VertexOffset, VertexSize;
    uinteger TriangleOffset, TriangleSize;
};

struct ModelResourceTriangleType
{
    uinteger Vertex[3];
};

struct ModelResourceAdjacencyType
{
    uinteger Triangle[3];
};

struct ModelResourceJointOldType
{
	uinteger Name;
	integer Parent;
	float Translate[3], Rotate[3], Scale[3];
};

struct ModelResourceJointType
{
    uinteger Name;
    integer Parent;
    float Translate[3], Rotate[4], Scale[3];
};

struct ModelResourcePoseOldType
{
	integer Parent;
	uinteger Mask;
	float ChannelOffset[9];
	float ChannelScale[9];
};

struct ModelResourcePoseType
{
    integer Parent;
    uinteger Mask;
    float ChannelOffset[10];
    float ChannelScale[10];
};

struct ModelResourceAnimationType
{
    uinteger Name;
    uinteger FrameOffset, FrameSize;
    float FrameRate;
    uinteger Flags;
};

struct ModelResourceVertexArrayType
{
    uinteger Type;
    uinteger Flags;
    uinteger Format;
    uinteger Size;
    uinteger Offset;
};

struct ModelResourceSharedVertexType
{
	integer Index;
	integer Weld;
};

struct ModelResourceBoundsType
{
    float BoundingBoxMin[3], BoundingBoxMax[3];
    float XYRadius, Radius;
};

struct ModelResourceExtensionType
{
	uinteger Name;
	uinteger DataSize, DataOffset;
	uinteger ExtensionOffset;
};

struct ModelResourceImplType
{
	Vector Meshes;			//< typename ModelResourceMeshType
	Vector Triangles;		//< typename ModelResourceTriangleType
	Vector Neighbors;		//< typename ModelResourceTriangleType
	Vector VertexMap;		//< typename ModelResourceSharedVertexType
	Vector VertexArrays;	//< typename ModelResourceVertexArrayType
	Vector VertexData;		//< typename uint8
	Vector Animations;		//< typename ModelResourceAnimationType
	Vector Joints;			//< typename ModelResourceJointType
	Vector Poses;			//< typename ModelResourcePoseType
	Vector Frames;			//< typename ModelResourceTransformType
	Vector Bounds;			//< typename ModelResourceBoundsType
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////


//bool ModelLoadFromFile


////////////////////////////////////////////////////////////
/// Create a model resource representation
////////////////////////////////////////////////////////////
void ModelResourceCreate(struct ModelResourceImplType * ModelResource)
{
	if (ModelResource)
	{
		ModelResource->Meshes = VectorNew(sizeof(struct ModelResourceMeshType));
		ModelResource->Triangles = VectorNew(sizeof(struct ModelResourceTriangleType));
		ModelResource->Neighbors = VectorNew(sizeof(struct ModelResourceTriangleType));
		ModelResource->VertexArrays = VectorNew(sizeof(struct ModelResourceVertexArrayType));
		ModelResource->VertexMap = VectorNew(sizeof(struct ModelResourceSharedVertexType));
		ModelResource->VertexData = VectorNew(sizeof(uint8));
		ModelResource->Animations = VectorNew(sizeof(struct ModelResourceAnimationType));
		ModelResource->Joints = VectorNew(sizeof(struct ModelResourceJointType));
		ModelResource->Poses = VectorNew(sizeof(struct ModelResourcePoseType));
		ModelResource->Frames = VectorNew(sizeof(struct ModelResourceTransformType));
		ModelResource->Bounds = VectorNew(sizeof(struct ModelResourceBoundsType));
	}
}

////////////////////////////////////////////////////////////
/// Clear a model resource representation
////////////////////////////////////////////////////////////
void ModelResourceClear(struct ModelResourceImplType * ModelResource)
{
	if (ModelResource)
	{
		VectorClear(ModelResource->Meshes);
		VectorClear(ModelResource->Triangles);
		VectorClear(ModelResource->Neighbors);
		VectorClear(ModelResource->VertexArrays);
		VectorClear(ModelResource->VertexData);
		VectorClear(ModelResource->Animations);
		VectorClear(ModelResource->Joints);
		VectorClear(ModelResource->Poses);
		VectorClear(ModelResource->Frames);
		VectorClear(ModelResource->Bounds);
	}
}

////////////////////////////////////////////////////////////
/// Destroy a model resource representation
////////////////////////////////////////////////////////////
void ModelResourceDestroy(struct ModelResourceImplType * ModelResource)
{
	if (ModelResource)
	{
		VectorDestroy(ModelResource->Meshes);
		VectorDestroy(ModelResource->Triangles);
		VectorDestroy(ModelResource->Neighbors);
		VectorDestroy(ModelResource->VertexArrays);
		VectorDestroy(ModelResource->VertexData);
		VectorDestroy(ModelResource->Animations);
		VectorDestroy(ModelResource->Joints);
		VectorDestroy(ModelResource->Poses);
		VectorDestroy(ModelResource->Frames);
		VectorDestroy(ModelResource->Bounds);
	}
}
