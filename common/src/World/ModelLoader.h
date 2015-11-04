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

#ifndef WORLD_MODEL_LOADER_H
#define WORLD_MODEL_LOADER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Vector.h>
#include <Math/Geometry/Quaternion.h>
#include <Math/Geometry/Matrix.h>
#include <DataType/Vector.h>
#include <DataType/HashMap.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct ModelResourceTransformType
{
	struct Vector3f Position;
	struct Quaternion Orientation;
	struct Vector3f Scale;
};

struct ModelResourceType
{
	// TODO:
	Vector Poses;			//< typename ModelResourceTransformType
	Vector Joints;			//< typename Matrix34f
	Vector Frames;			//< typename integer
	Vector Animations;		//< typename integer
};

/*
vector<Vec4> mpositions, epositions, etexcoords, etangents, ecolors, ecustom[10];
vector<Vec3> enormals, ebitangents;
vector<blendcombo> mblends, eblends;
vector<etriangle> etriangles;
vector<esmoothgroup> esmoothgroups;
vector<int> esmoothindexes;
vector<uchar> esmoothedges;
vector<ejoint> ejoints;
// vector<transform> eposes;
vector<Matrix3x4> mjoints;
// --------------------vector<int> eframes;
// --------------------vector<eanim> eanims;
vector<emesh> emeshes;
vector<evarray> evarrays;
hashtable<const char *, char *> enames;
*/



/*
////////////////////////////////////////////////////////////
// Forward declarations
////////////////////////////////////////////////////////////
struct ModelLoaderOnLoadCallbackType;

////////////////////////////////////////////////////////////
// Type definitions
////////////////////////////////////////////////////////////
typedef bool (*ModelLoaderOnLoadCallbackFunc)(struct ModelLoaderOnLoadCallbackType *);


////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct ModelLoaderStaticMeshOnLoadCallbackImplType
{
	Vector Positions;
	Vector Normals;
	Vector TextureCoords;
	Vector Indices;
	Vector Textures;
};

struct ModelLoaderOnLoadCallbackType
{
	HashData Id;
	void * Model;
	
	union
	{
		struct ModelLoaderStaticMeshOnLoadCallbackImplType * StaticMesh;
		void * Derived;
	} Callback;

	ModelLoaderOnLoadCallbackFunc Callback;
};

struct ModelLoaderOnLoad
*/




#endif // WORLD_MODEL_LOADER_H
