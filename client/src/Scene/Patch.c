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
#include <Scene/Patch.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Allocate a TriangleNode from the pool
////////////////////////////////////////////////////////////
struct TriangleNode * TrianglePoolAllocate(struct TrianglePoolType * TrianglePool)
{
	struct TriangleNode * Triangles;

	// IF we've run out of TriangleNodes, just return NULL (this is handled gracefully)
	if (TrianglePool->Count >= TrianglePool->Size)
		return NULL;

	Triangles = &(TrianglePool->Nodes[TrianglePool->Count++]);
	Triangles->LeftChild = Triangles->RightChild = NULL;

	return Triangles;
}

////////////////////////////////////////////////////////////
/// Initialize the pool
////////////////////////////////////////////////////////////
void TrianglePoolCreate(struct TrianglePoolType * Pool, uint32 Size)
{
	Pool->Count = 0;
	Pool->Size	= Size;
	Pool->Nodes = (struct TriangleNode*)MemoryAllocate(sizeof(struct TriangleNode) * Pool->Size);
}

////////////////////////////////////////////////////////////
/// Destroy the pool
////////////////////////////////////////////////////////////
void TrianglePoolDestroy(struct TrianglePoolType * Pool)
{
	Pool->Count = Pool->Size = 0;
	MemoryDeallocate(Pool->Nodes);
}


////////////////////////////////////////////////////////////
/// Initialize a patch
////////////////////////////////////////////////////////////
void PatchCreate(struct PatchType * Patch, struct Vector2f * Position, uint8 * HeightMap)
{
	// Clear all the relationships
	Patch->BaseLeft.RightNeighbor = Patch->BaseLeft.LeftNeighbor = Patch->BaseRight.RightNeighbor =
	Patch->BaseRight.LeftNeighbor = Patch->BaseLeft.LeftChild = Patch->BaseLeft.RightChild =
	Patch->BaseRight.LeftChild = Patch->BaseLeft.LeftChild = NULL;

	// Attach the two Base triangles together
	Patch->BaseLeft.BaseNeighbor = &Patch->BaseRight;
	Patch->BaseRight.BaseNeighbor = &Patch->BaseLeft;

	// Store Patch offsets for the world and heightmap
	Vector2fCopy(&Patch->Position, Position);

	// Store pointer to first byte of the height data for this patch
	Patch->HeightMap = HeightMap;

	// Initialize flags
	Patch->VarianceDirty = true;
	Patch->Visible = false;

	// Initialize height bounds
	Patch->MaxHeight = FLT_MIN;
	Patch->MinHeight = FLT_MAX;
}

////////////////////////////////////////////////////////////
/// Destroy a patch
////////////////////////////////////////////////////////////
void PatchDestroy(struct PatchType * Patch)
{
	MemoryDeallocate(Patch->VarianceLeft);
	MemoryDeallocate(Patch->VarianceRight);
}

////////////////////////////////////////////////////////////
/// Reset the patch
////////////////////////////////////////////////////////////
void PatchReset(struct PatchType * Patch)
{
	// Assume patch is not visible
	Patch->Visible = false;

	// Reset the important relationships
	Patch->BaseLeft.LeftChild = Patch->BaseLeft.RightChild = Patch->BaseRight.LeftChild = Patch->BaseLeft.LeftChild = NULL;

	// Attach the two base triangles together
	Patch->BaseLeft.BaseNeighbor = &Patch->BaseRight;
	Patch->BaseRight.BaseNeighbor = &Patch->BaseLeft;

	// Clear the other relationships
	Patch->BaseLeft.RightNeighbor = Patch->BaseLeft.LeftNeighbor =
	Patch->BaseRight.RightNeighbor = Patch->BaseRight.LeftNeighbor = NULL;
}

////////////////////////////////////////////////////////////
/// Split a single Triangle and link it into the mesh
////////////////////////////////////////////////////////////
void PatchSplit(struct TrianglePoolType * TrianglePool, struct TriangleNode * Triangle)
{
	// We are already split, no need to do it again.
	if (Triangle->LeftChild)
		return;

	// If this triangle is not in a proper diamond, force split our base neighbor
	if (Triangle->BaseNeighbor && (Triangle->BaseNeighbor->BaseNeighbor != Triangle))
	{
		PatchSplit(TrianglePool, Triangle->BaseNeighbor);
	}

	// Create children and link into mesh
	Triangle->LeftChild  = TrianglePoolAllocate(TrianglePool);
	Triangle->RightChild = TrianglePoolAllocate(TrianglePool);

	// If creation failed, just exit
	if (!Triangle->LeftChild || !Triangle->RightChild)
		return;

	// Fill in the information we can get from the parent (neighbor pointers)
	Triangle->LeftChild->BaseNeighbor  = Triangle->LeftNeighbor;
	Triangle->LeftChild->LeftNeighbor  = Triangle->RightChild;

	Triangle->RightChild->BaseNeighbor  = Triangle->RightNeighbor;
	Triangle->RightChild->RightNeighbor = Triangle->LeftChild;

	// Link our Left Neighbor to the new children
	if (Triangle->LeftNeighbor != NULL)
	{
		if (Triangle->LeftNeighbor->BaseNeighbor == Triangle)
		{
			Triangle->LeftNeighbor->BaseNeighbor = Triangle->LeftChild;
		}
		else if (Triangle->LeftNeighbor->LeftNeighbor == Triangle)
		{
			Triangle->LeftNeighbor->LeftNeighbor = Triangle->LeftChild;
		}
		else if (Triangle->LeftNeighbor->RightNeighbor == Triangle)
		{
			Triangle->LeftNeighbor->RightNeighbor = Triangle->LeftChild;
		}
		else
			; // Illegal Left Neighbor!
	}

	// Link our Right Neighbor to the new children
	if (Triangle->RightNeighbor != NULL)
	{
		if (Triangle->RightNeighbor->BaseNeighbor == Triangle)
		{
			Triangle->RightNeighbor->BaseNeighbor = Triangle->RightChild;
		}
		else if (Triangle->RightNeighbor->RightNeighbor == Triangle)
		{
			Triangle->RightNeighbor->RightNeighbor = Triangle->RightChild;
		}
		else if (Triangle->RightNeighbor->LeftNeighbor == Triangle)
		{
			Triangle->RightNeighbor->LeftNeighbor = Triangle->RightChild;
		}
		else
			;// Illegal Right Neighbor!
	}

	// Link our Base Neighbor to the new children
	if (Triangle->BaseNeighbor != NULL)
	{
		if (Triangle->BaseNeighbor->LeftChild)
		{
			Triangle->BaseNeighbor->LeftChild->RightNeighbor = Triangle->RightChild;
			Triangle->BaseNeighbor->RightChild->LeftNeighbor = Triangle->LeftChild;
			Triangle->LeftChild->RightNeighbor = Triangle->BaseNeighbor->RightChild;
			Triangle->RightChild->LeftNeighbor = Triangle->BaseNeighbor->LeftChild;
		}
		else
			PatchSplit(TrianglePool, Triangle->BaseNeighbor);  // Base Neighbor was not split yet, so do that now
	}
	else
	{
		// An edge triangle, trivial case
		Triangle->LeftChild->RightNeighbor = NULL;
		Triangle->RightChild->LeftNeighbor = NULL;
	}
}
