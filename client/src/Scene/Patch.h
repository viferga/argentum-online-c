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
