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
#include <System/Memory/General.h>
#include <Scene/Terrain.h>
#include <Scene/TerrainLoader.h>
#include <Math/Geometry/Bounding/Box.h>
#include <Graphics/Device.h> //todo: remove this?

////////////////////////////////////////////////////////////
// Internal definitions
////////////////////////////////////////////////////////////
#define DEFAULT_FRAME_VARIANCE		50		//< Beginning frame varience
#define DEFAULT_POOL_SIZE			25000	//< Triangle pool size
#define DEFAULT_MIN_POOL_SIZE		100		//< Triangle pool minimun size
#define DEFAULT_DESIRED_TRIANGLES	10000	//< Desired number of Binary Triangle tessellations per frame

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Computes Variance over the entire tree
///	Does not examine node relationships
////////////////////////////////////////////////////////////
uint8 TerrainPatchRecursComputeVariance(struct TerrainType * Terrain,
										struct PatchType * Patch,
										struct Vector3i * Left,
										struct Vector3i * Right,
										struct Vector3i * Apex,
										uint32 Node)
{
	//        /|\
	//      /  |  \
	//    /    |    \
	//  /      |      \
	//  ~~~~~~~*~~~~~~~  <-- Compute the X and Y coordinates of '*'

	struct Vector3i Center;
	uint8 Variance;

	// Compute X and Y coordinates of center of Hypotenuse
	Vector3iSet(&Center, (Left->x + Right->x) >> 1, (Left->y + Right->y) >> 1, 0);

	// Get the height value at the middle of the Hypotenuse
	Center.z = Patch->HeightMap[(Center.y * Terrain->SizeMap) + Center.x];

	// Update height limits
	if ((float)Center.z > Patch->MaxHeight)
	{
		Patch->MaxHeight = (float)Center.z;
	}

	if ((float)Center.z < Patch->MinHeight)
	{
		Patch->MinHeight = (float)Center.z;
	}

	// Variance of this triangle is the actual height at it's hypotenuse midpoint minus the interpolated height
	// Use values passed on the stack instead of re-accessing the Height Field
	Variance = abs(Center.z - ((Left->z + Right->z) >> 1));

	// Since we're after speed and not perfect representations,
	// only calculate variance down to an 8x8 block
	if ((abs(Left->x - Right->x) >= 8) || (abs(Left->y - Right->y) >= 8))
	{
		// Final Variance for this node is the max of it's own variance and that of it's children.
		Variance = max(Variance, TerrainPatchRecursComputeVariance(Terrain, Patch, Apex, Left, &Center, Node << 1));
		Variance = max(Variance, TerrainPatchRecursComputeVariance(Terrain, Patch, Right, Apex, &Center, (Node << 1) + 1));
	}

	// Store the final variance for this node. Note Variance is never zero
	if (Node < (uint32)(1 << Terrain->VarianceDepth))
	{
		Patch->CurrentVariance[Node] = Variance + 1;
	}

	return Variance;
}

////////////////////////////////////////////////////////////
/// Compute the variance tree for each of
///	the binary triangles in this patch
////////////////////////////////////////////////////////////
void TerrainPatchComputeVariance(struct TerrainType * Terrain, struct PatchType * Patch)
{
	struct Vector3i Left, Right, Apex;

	// Compute variance on each of the base triangles

	// Calculate left variance
	Patch->CurrentVariance = Patch->VarianceLeft;

	Vector3iSet(&Left, 0, Terrain->PatchSize, Patch->HeightMap[Terrain->PatchSize * Terrain->SizeMap]);
	Vector3iSet(&Right, Terrain->PatchSize, 0, Patch->HeightMap[Terrain->PatchSize]);
	Vector3iSet(&Apex, 0, 0, Patch->HeightMap[0]);

	TerrainPatchRecursComputeVariance(Terrain, Patch, &Left, &Right, &Apex, 1);

	// Calculate right variance
	Patch->CurrentVariance = Patch->VarianceRight;

	Vector3iSet(&Left, Terrain->PatchSize, 0, Patch->HeightMap[Terrain->PatchSize]);
	Vector3iSet(&Right, 0, Terrain->PatchSize, Patch->HeightMap[Terrain->PatchSize * Terrain->SizeMap]);
	Vector3iSet(&Apex, Terrain->PatchSize, Terrain->PatchSize, Patch->HeightMap[(Terrain->PatchSize * Terrain->SizeMap) + Terrain->PatchSize]);

	TerrainPatchRecursComputeVariance(Terrain, Patch, &Left, &Right, &Apex, 1);

	// Clear the dirty flag for this patch
	Patch->VarianceDirty = false;
}

////////////////////////////////////////////////////////////
/// Set patch's visibility flag
////////////////////////////////////////////////////////////
void TerrainPatchSetVisibility(struct TerrainType * Terrain, struct PatchType * Patch, struct FrustumType * Frustum)
{
	struct BoundingBox PatchBox;
	struct Vector3f Min, Max;

	BoundingBoxSet(&PatchBox,
				   Vector3fSetImpl(&Min, Patch->Position.x, Patch->MinHeight, -(Patch->Position.x + (float)Terrain->PatchSize)),
				   Vector3fSetImpl(&Max, Patch->Position.y + (float)Terrain->PatchSize, Patch->MaxHeight, -Patch->Position.y));

	Patch->Visible = FrustumCheckBoundingBox(Frustum, &PatchBox, BOUNDING_BOX_INSIDE);
}

struct PatchType * TerrainGetPatch(struct TerrainType * Terrain, uint32 x, uint32 y)
{
	return &Terrain->Patches[x * Terrain->PatchCount + y];
}

struct TerrainType * TerrainCreate()
{
	struct TerrainType * Terrain;

	// Allocate object
	Terrain = (struct TerrainType*)MemoryAllocate(sizeof(struct TerrainType));

	if (Terrain != NULL)
	{
		Terrain->BuildStage = TERRAIN_BUILD_STAGE_IDLE;
		Terrain->Index = 0;
		Terrain->PatchCount = Terrain->PatchSize = Terrain->SizeMap = 0;
		Terrain->HeightMap = NULL;
		Terrain->Patches = NULL;
		Terrain->TriangleDesired = 0;
		Terrain->TrianglePool.Count = Terrain->TrianglePool.Size = 0;
		Terrain->TrianglePool.Nodes = NULL;
		Terrain->FrameVariance = Terrain->VarianceDepth = 0;
		Terrain->ZoneCoord = NULL;
		Terrain->Hypotenuse = NULL;
		Terrain->ViewPoint = NULL;
	}

	return Terrain;
}

void TerrainDestroy(struct TerrainType * Terrain)
{
	uint32 i;

	// Delete all patches
	for (i = 0; i < Terrain->PatchCount * Terrain->PatchCount; i++)
	{
		PatchDestroy(&Terrain->Patches[i]);
	}
	
	MemoryDeallocate(Terrain->Patches);

	// Destroy the triangle pool
	TrianglePoolDestroy(&Terrain->TrianglePool);

	// Deallocate heightmap
	MemoryDeallocate(Terrain->HeightMap);

	// Deallocate texture stuff
	MemoryDeallocate(Terrain->ZoneCoord);
	MemoryDeallocate(Terrain->Hypotenuse);
}

bool TerrainInitialize(struct TerrainType * Terrain, char * Path)
{
	// Store the height field array
	if (TerrainLoadFromFile(Terrain, Path))
	{
		struct PatchType * Patch;
		uint32 x, y;

		// Perform some bounds checking on the define statements
		if (Terrain->TriangleDesired > Terrain->TrianglePool.Size)
			return false;

		if (Terrain->TrianglePool.Size < DEFAULT_MIN_POOL_SIZE)
			return false;

		// Initialize all terrain patches
		Terrain->PatchSize = Terrain->SizeMap / Terrain->PatchCount;

		Terrain->VarianceDepth = (uint32)(sqrt(Terrain->PatchSize) + 1);

		Terrain->Patches = (struct PatchType*)MemoryAllocate(sizeof(struct PatchType) * Terrain->PatchCount * Terrain->PatchCount);

		for (y = 0; y < Terrain->PatchCount; y++)
		{
			for (x = 0; x < Terrain->PatchCount; x++)
			{
				struct Vector2f Position;
				uint32 HeightMapPointer;

				Patch = TerrainGetPatch(Terrain, y, x);

				Vector2fSet(&Position, (float)x * Terrain->PatchSize, (float)y * Terrain->PatchSize);

				HeightMapPointer = (y * Terrain->PatchSize) * Terrain->SizeMap + (x * Terrain->PatchSize);

				PatchCreate(Patch, &Position, &Terrain->HeightMap[HeightMapPointer]);

				// Initialize variance trees
				Patch->VarianceLeft = (uint8*)MemoryAllocate(sizeof(uint8) * (1 << Terrain->VarianceDepth));
				Patch->VarianceRight = (uint8*)MemoryAllocate(sizeof(uint8) * (1 << Terrain->VarianceDepth));

				TerrainPatchComputeVariance(Terrain, Patch);
			}
		}

		// Initialize terrain coordinates (todo)
		//Terrain->Hypotenuse = NULL;
		//Terrain->ZoneCoord

		return true;
	}

    return false;
}

float TerrainGetHeight(struct TerrainType * Terrain, uint32 x, uint32 y)
{
	// todo: review properly positions
	if (x < Terrain->SizeMap && y < Terrain->SizeMap)
	{
		return (float)Terrain->HeightMap[y * Terrain->SizeMap + x];
	}
	
	return 0.0f;
}

void TerrainAttachCamera(struct TerrainType * Terrain, struct CameraType * Camera)
{
	// Attach camera
	Terrain->ViewPoint = Camera;
	
	// Reset the roam
	TerrainReset(Terrain);
}

void TerrainReset(struct TerrainType * Terrain)
{
	// Perform simple visibility culling on entire patches
	//   - Define a triangle set back from the camera by one patch size, following the angle of the frustum
	//   - A patch is visible if it's center point is included in the angle: Left, Eye, Right
	//   - This visibility test is only accurate if the camera cannot look up or down significantly

	uint32 x, y;
	struct PatchType * Patch;

	// Set the next deallocate triangle pointer back to the beginning
	Terrain->TrianglePool.Count = 0;

	// Reset rendered triangle count (debug)
	// ..

	// Go through the patches performing resets, compute variances, and linking
	for (y = 0; y < Terrain->PatchCount; y++)
	{
		for (x = 0; x < Terrain->PatchCount; x++)
		{
			Patch = TerrainGetPatch(Terrain, y, x);
			
			// Reset the patch
			PatchReset(Patch);
			
			// Check visibility
			TerrainPatchSetVisibility(Terrain, Patch, &Terrain->ViewPoint->Frustum);
			
			// Check to see if this patch has been deformed since last frame
			// If so, recompute the varience tree for it
			if (Patch->VarianceDirty)
			{
				TerrainPatchComputeVariance(Terrain, Patch);
			}

			if (Patch->Visible)
			{
				// Link all the patches together
				if (x > 0)
				{
					Patch->BaseLeft.LeftNeighbor = &TerrainGetPatch(Terrain, y, x - 1)->BaseRight;
				}
				else
				{
					// Link to bordering terrain here.. (todo)
					Patch->BaseLeft.LeftNeighbor = NULL;
				}

				if (x < (Terrain->PatchCount - 1))
				{
					Patch->BaseRight.LeftNeighbor = &TerrainGetPatch(Terrain, y, x + 1)->BaseLeft;
				}
				else
				{
					// Link to bordering terrain here.. (todo)
					Patch->BaseRight.LeftNeighbor = NULL;
				}

				if (y > 0)
				{
					Patch->BaseLeft.RightNeighbor = &TerrainGetPatch(Terrain, y - 1, x)->BaseRight;
				}
				else
				{
					// Link to bordering terrain here.. (todo)
					Patch->BaseLeft.RightNeighbor = NULL;
				}

				if (y < (Terrain->PatchCount - 1))
				{
					Patch->BaseRight.RightNeighbor = &TerrainGetPatch(Terrain, y + 1, x)->BaseLeft;
				}
				else
				{
					// Link to bordering terrain here.. (todo)
					Patch->BaseRight.RightNeighbor = NULL;
				}
			}
		}
	}
}

////////////////////////////////////////////////////////////
/// Tessellate a Patch
/// Will continue to split until the variance metric is met
////////////////////////////////////////////////////////////
void TerrainPatchRecursTessellate(	struct TerrainType * Terrain,
									struct PatchType * Patch,
									struct TriangleNode * Triangle,
									struct Vector2i * Left,
									struct Vector2i * Right,
									struct Vector2i * Apex,
									uint32 Node,
									struct Vector3f * Target)
{
	float TriVariance;
	struct Vector2i Center;

	// Compute X, Y coordinates of center of Hypotenuse
	Vector2iSet(&Center, (Left->x + Right->x) >> 1, (Left->y + Right->y) >> 1);

	if (Node < (uint32)(1 << Terrain->VarianceDepth))
	{
		// Extremely slow distance metric (sqrt is used)
		// Replace this with a faster one!
		float Distance = 1.0f + sqrtf( sqr((float)Center.x - Target->x) +
									   sqr((float)Center.y - Target->z) );
		
		// Egads!  A division too?  What's this world coming to!
		// This should also be replaced with a faster operation
		TriVariance = ((float)Patch->CurrentVariance[Node] * Terrain->SizeMap * 2) / Distance;	// Take both distance and variance into consideration
	}

	if ( (Node >= (uint32)(1 << Terrain->VarianceDepth)) ||	// IF we do not have variance info for this node, then we must have gotten here by splitting, so continue down to the lowest level
		(TriVariance > (float)Terrain->FrameVariance))		// OR if we are not below the variance tree, test for variance
	{
		// Split this triangle
		PatchSplit(&Terrain->TrianglePool, Triangle);
		
		if (Triangle->LeftChild &&										// If this triangle was split, try to split it's children as well
			((abs(Left->x - Right->x) >= 3) || (abs(Left->y - Right->y) >= 3)))	// Tessellate all the way down to one vertex per height field entry
		{
			TerrainPatchRecursTessellate(Terrain, Patch, Triangle->LeftChild,  Apex, Left, &Center, Node << 1, Target);
			TerrainPatchRecursTessellate(Terrain, Patch, Triangle->RightChild, Right, Apex, &Center, (Node << 1) + 1, Target);
		}
	}
}

void TerrainTessellate(struct TerrainType * Terrain)
{
	// Perform Tessellation
	uint32 i;
	struct PatchType * Patch;

	for (i = 0; i < Terrain->PatchCount * Terrain->PatchCount; i++)
	{
		Patch = &Terrain->Patches[i];

		// Split each of the base triangles
		if (Patch->Visible)
		{
			struct Vector2i Left, Right, Apex;

			// Left base triangle
			Patch->CurrentVariance = Patch->VarianceLeft;

			Vector2iSet(&Left, (int32)Patch->Position.x, (int32)Patch->Position.y + Terrain->PatchSize);
			Vector2iSet(&Right, (int32)Patch->Position.x + Terrain->PatchSize, (int32)Patch->Position.y);
			Vector2iSet(&Apex, (int32)Patch->Position.x, (int32)Patch->Position.y);

			TerrainPatchRecursTessellate(Terrain, Patch, &Patch->BaseLeft,
										&Left, &Right, &Apex, 1,
										&Terrain->ViewPoint->Target); // review view point target properly

			// Right base triangle
			Patch->CurrentVariance = Patch->VarianceRight;

			Vector2iSet(&Left, (int32)Patch->Position.x + Terrain->PatchSize, (int32)Patch->Position.y);
			Vector2iSet(&Right, (int32)Patch->Position.x, (int32)Patch->Position.y + Terrain->PatchSize);
			Vector2iSet(&Apex, (int32)Patch->Position.x + Terrain->PatchSize,	(int32)Patch->Position.y + Terrain->PatchSize);

			TerrainPatchRecursTessellate(Terrain, Patch, &Patch->BaseRight,
										&Left, &Right, &Apex, 1,
										&Terrain->ViewPoint->Target); // review view point target properly
		}
	}
}

////////////////////////////////////////////////////////////
/// Render the tree
////////////////////////////////////////////////////////////
void TerrainPatchRecursRender(struct TerrainType * Terrain,
							  struct PatchType * Patch,
							  struct TriangleNode * Triangle,
							  struct Vector2i * Left,
							  struct Vector2i * Right,
							  struct Vector2i * Apex)
{
	if (Triangle->LeftChild)
	{
		// All non-leaf nodes have both children, so just check for one
		struct Vector2i Center;

		// Compute X, Y coordinates of center of Hypotenuse
		Vector2iSet(&Center, (Left->x + Right->x) >> 1, (Left->y + Right->y) >> 1);

		TerrainPatchRecursRender(Terrain, Patch, Triangle->LeftChild, Apex, Left, &Center);
		TerrainPatchRecursRender(Terrain, Patch, Triangle->RightChild, Right, Apex, &Center);
	}
	else
	{
		// A leaf node!  Output a triangle to be rendered
		GLfloat LeftZ  = Patch->HeightMap[(Left->y  * Terrain->SizeMap) + Left->x ];
		GLfloat RightZ = Patch->HeightMap[(Right->y * Terrain->SizeMap) + Right->x];
		GLfloat ApexZ  = Patch->HeightMap[(Apex->y  * Terrain->SizeMap) + Apex->x ];


		// Perform polygon coloring based on a height sample
		float fColor = (60.0f + LeftZ) / 256.0f;
		if ( fColor > 1.0f )  fColor = 1.0f;

		// Output the LEFT VERTEX for the triangle
		glVertex3f((GLfloat)Left->x,
				   (GLfloat)LeftZ,
				   (GLfloat)Left->y);

		//if ( gDrawMode == DRAW_USE_TEXTURE ||	// Gaurad shading based on height samples instead of light normal
		//	 gDrawMode == DRAW_USE_FILL_ONLY )
		//{
			fColor = (60.0f + RightZ) / 256.0f;
			if ( fColor > 1.0f )  fColor = 1.0f;
			glColor3f( fColor, fColor, fColor );
		//}

		// Output the RIGHT VERTEX for the triangle
		glVertex3f((GLfloat)Right->x,
				   (GLfloat)RightZ,
				   (GLfloat)Right->y);


		//if ( gDrawMode == DRAW_USE_TEXTURE ||	// Gaurad shading based on height samples instead of light normal
		//	 gDrawMode == DRAW_USE_FILL_ONLY )
		//{
			fColor = (60.0f + ApexZ) / 256.0f;
			if ( fColor > 1.0f )  fColor = 1.0f;
			glColor3f( fColor, fColor, fColor );
		//}

		// Output the APEX VERTEX for the triangle
		glVertex3f((GLfloat)Apex->x,
				   (GLfloat)ApexZ,
				   (GLfloat)Apex->y );

		// Actual number of rendered triangles...
		// TriangleRenderCount++;
	}
}

// todoooooooooooooooooooo
void TerrainRender(struct TerrainType * Terrain)
{
	// Light values and coordinates
	GLfloat whiteLight[]    = { 0.45f,  0.45f, 0.45f, 1.0f };
	GLfloat ambientLight[]  = { 0.25f,  0.25f, 0.25f, 1.0f };
	GLfloat diffuseLight[]  = { 0.50f,  0.50f, 0.50f, 1.0f };
	GLfloat lightPos[]      = { 0.00f,300.00f, 0.00f, 0.0f };

	uint32 i;
	struct PatchType * Patch;

	struct Vector2i Left, Right, Apex;

	glPushMatrix();

	// Scale the terrain by the terrain scale specified at compile time
	//glScalef(Terrain->Scale.x, Terrain->Scale.y, Terrain->Scale.z);

	//glTranslatef(-50.0f, -20.0f, -50.0f);

	//glTranslatef(-PATCH_MAP_SIZE * 0.5f, 0.0f, -PATCH_MAP_SIZE * 0.5f);

	//glTranslatef((-PATCH_MAP_SIZE * 0.5f) * Terrain->Scale.x, 0.0f, (-PATCH_MAP_SIZE * 0.5f) * Terrain->Scale.z);

	glEnable(GL_DEPTH_TEST);	// Hidden surface removal
	glFrontFace(GL_CCW);		// Counter clock-wise polygons face out
	glEnable(GL_CULL_FACE);		// Cull back-facing triangles
	
	// Setup and enable light 0
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT,ambientLight);
	glLightfv(GL_LIGHT0,GL_AMBIENT,ambientLight);
	glLightfv(GL_LIGHT0,GL_DIFFUSE,diffuseLight);
	glLightfv(GL_LIGHT0,GL_POSITION,lightPos);
	glEnable(GL_LIGHT0);

	// Enable color tracking
	glEnable(GL_COLOR_MATERIAL);
	
	// Set Material properties to follow glColor values
	glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

	// Set the color for the landscape
	glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, whiteLight);

	for (i = 0; i < Terrain->PatchCount * Terrain->PatchCount; i++)
	{
		Patch = &Terrain->Patches[i];

//		todo: solve culling properly
//		if (Patch->Visible)
//		{
			// Store old matrix
			glPushMatrix();
			
			// Translate the patch to the proper world coordinates
			glTranslatef((GLfloat)Patch->Position.x, 0, (GLfloat)Patch->Position.y);
			glBegin(GL_TRIANGLES); // todo: improve this..

				Vector2iSet(&Left, 0, Terrain->PatchSize);
				Vector2iSet(&Right, Terrain->PatchSize,	0);
				Vector2iSet(&Apex, 0, 0);
				
				TerrainPatchRecursRender(Terrain, Patch, &Patch->BaseLeft, &Left, &Right, &Apex);
				
				Vector2iSet(&Left, Terrain->PatchSize, 0);
				Vector2iSet(&Right, 0, Terrain->PatchSize);
				Vector2iSet(&Apex, Terrain->PatchSize, Terrain->PatchSize);

				TerrainPatchRecursRender(Terrain, Patch, &Patch->BaseRight, &Left, &Right, &Apex);
			glEnd();
			
			// Restore the matrix
			glPopMatrix();
//		}
	}

	// Check to see if we got close to the desired number of triangles
	// Adjust the frame variance to a better value
	if (Terrain->TrianglePool.Count != Terrain->TriangleDesired)
	{
		float PatchFrameVariance = (Terrain->TrianglePool.Count - Terrain->TriangleDesired) / (float)Terrain->TriangleDesired;

		// Bounds checking
		if ((PatchFrameVariance + Terrain->FrameVariance) >= 0.0f)
		{
			Terrain->FrameVariance += (uint32)PatchFrameVariance;
		}
		else
		{
			Terrain->FrameVariance = 0;
		}
	}

	glPopMatrix();
}

void TerrainUpdate(struct TerrainType * Terrain, float ElapsedTime)
{
	TerrainReset(Terrain);
	TerrainTessellate(Terrain);
}
