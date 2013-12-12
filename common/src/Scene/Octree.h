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

#ifndef SCENE_OCTREE_H
#define SCENE_OCTREE_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Bounding/Frustum.h>
#include <Math/Geometry/Bounding/Box.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define OCT_NODE_TYPE_NULL			0x00	///< No initialized node
#define OCT_NODE_TYPE_ROOT			0x01	///< Root of octree
#define OCT_NODE_TYPE_NODE			0x02	///< Default node (with children)
#define OCT_NODE_TYPE_LEAF			0x03	///< Leaf node (without children)

#define OCT_MIN_ENTITY_SIZE			0x03
#define OCT_MAX_ENTITY_SIZE			0x06
#define OCT_MAX_DEPTH				0x06

#define OCT_TOP_LEFT_FRONT			0x00
#define OCT_TOP_LEFT_BACK			0x01
#define OCT_TOP_RIGHT_BACK			0x02
#define OCT_TOP_RIGHT_FRONT			0x03
#define OCT_BOTTOM_LEFT_FRONT		0x04
#define OCT_BOTTOM_LEFT_BACK		0x05
#define OCT_BOTTOM_RIGHT_BACK		0x06
#define OCT_BOTTOM_RIGHT_FRONT		0x07

#define OCT_X_BIT					0x01
#define OCT_Y_BIT					0x02
#define OCT_Z_BIT					0x04

////////////////////////////////////////////////////////////
// Member Data
////////////////////////////////////////////////////////////
struct OctreeType
{
	struct OctreeType *  Parent;
	struct OctreeType *  Child[8];
	struct EntityList *  List;
	struct BoundingBox * Box;
	uint32				 Depth;
	uint32				 Type;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

struct OctreeType * OctreeCreate();

struct OctreeType * OctreeInitialize(struct OctreeType * Octree, struct OctreeType * Parent,
									 struct BoundingBox * Box, uint32 Depth, uint32 Type);

struct OctreeType * OctreeReset(struct OctreeType * Octree);

void OctreeDestroy(struct OctreeType * Octree);

void OctreeUpdate(struct OctreeType * Octree, float ElapsedTime);

bool OctreeHasChildren(struct OctreeType * Octree);

void OctreeSpawnEntity(struct OctreeType * Octree);

void OctreeCollectEntity(struct OctreeType * Octree, struct EntityList * List);

void OctreeCreateChildren(struct OctreeType * Octree);

void OctreeDestroyChildren(struct OctreeType * Octree);

void OctreeAddEntity(struct OctreeType * Octree, struct EntityType * Entity);

void OctreeRemoveEntity(struct OctreeType * Octree, struct EntityType * Entity);

#endif // SCENE_OCTREE_H
