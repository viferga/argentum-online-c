#include <Scene/Patch.h>
#include <Graphics/Device.h> //todo: remove this

float PatchFrameVariance  = 50;
int32 TriangleRenderCount = 0;

// Allocate a TriangleNode from the pool
struct TriangleNode * TrianglePoolAllocate(struct TrianglePoolType * TrianglePool)
{
	struct TriangleNode * Triangles;

	// IF we've run out of TriangleNodes, just return NULL (this is handled gracefully)
	if (TrianglePool->TriangleCount >= PATCH_POOL_SIZE)
		return NULL;

	Triangles = &(TrianglePool->Pool[TrianglePool->TriangleCount++]);
	Triangles->LeftChild = Triangles->RightChild = NULL;

	return Triangles;
}

/// Initialize a patch
void PatchCreate(struct PatchType * Patch, int32 HeightX, int32 HeightY, int32 WorldX, int32 WorldY, uint8 * HeightMap)
{
	// Clear all the relationships
	Patch->BaseLeft.RightNeighbor = Patch->BaseLeft.LeftNeighbor = Patch->BaseRight.RightNeighbor =
	Patch->BaseRight.LeftNeighbor = Patch->BaseLeft.LeftChild = Patch->BaseLeft.RightChild =
	Patch->BaseRight.LeftChild = Patch->BaseLeft.LeftChild = NULL;

	// Attach the two Base triangles together
	Patch->BaseLeft.BaseNeighbor = &Patch->BaseRight;
	Patch->BaseRight.BaseNeighbor = &Patch->BaseLeft;

	// Store Patch offsets for the world and heightmap
	Patch->World.x = (float)WorldX;
	Patch->World.y = (float)WorldY;

	// Store pointer to first byte of the height data for this patch
	Patch->HeightMap = &HeightMap[HeightY * PATCH_MAP_SIZE + HeightX];

	// Initialize flags
	Patch->VarianceDirty = true;
	Patch->Visible = false;
}

/// Reset the patch
void PatchReset(struct PatchType * Patch)
{
	// Assume patch is not visible
	Patch->Visible = false;

	// Reset the important relationships
	Patch->BaseLeft.LeftChild = Patch->BaseLeft.RightChild = Patch->BaseRight.LeftChild = Patch->BaseLeft.LeftChild = NULL;

	// Attach the two m_Base triangles together
	Patch->BaseLeft.BaseNeighbor = &Patch->BaseRight;
	Patch->BaseRight.BaseNeighbor = &Patch->BaseLeft;

	// Clear the other relationships
	Patch->BaseLeft.RightNeighbor = Patch->BaseLeft.LeftNeighbor =
	Patch->BaseRight.RightNeighbor = Patch->BaseRight.LeftNeighbor = NULL;
}

/// Compute the variance tree for each of the Binary Triangles in this patch
void PatchComputeVariance(struct PatchType * Patch)
{
	// Compute variance on each of the base triangles
	Patch->CurrentVariance = Patch->VarianceLeft;
	PatchRecursComputeVariance(Patch, 0,          PATCH_SIZE, Patch->HeightMap[PATCH_SIZE * PATCH_MAP_SIZE],
									  PATCH_SIZE, 0,          Patch->HeightMap[PATCH_SIZE],
									  0,          0,          Patch->HeightMap[0],
									  1);

	Patch->CurrentVariance = Patch->VarianceRight;
	PatchRecursComputeVariance(Patch, PATCH_SIZE, 0,          Patch->HeightMap[ PATCH_SIZE],
									  0,          PATCH_SIZE, Patch->HeightMap[ PATCH_SIZE * PATCH_MAP_SIZE],
									  PATCH_SIZE, PATCH_SIZE, Patch->HeightMap[(PATCH_SIZE * PATCH_MAP_SIZE) + PATCH_SIZE],
									  1);

	// Clear the dirty flag for this patch
	Patch->VarianceDirty = false;
}

/// Set patch's visibility flag
void PatchSetVisibility(struct PatchType * Patch, struct FrustumType * Frustum)
{
	/*
	// Get patch's center point
	int32 PatchCenterX = (int32)Patch->World.x + PATCH_SIZE / 2 - (1024 / 2);
	int32 PatchCenterY = (int32)Patch->World.y + PATCH_SIZE / 2 - (1024 / 2);
	
	// Set visibility flag (orientation of both triangles must be counter clockwise)
	Patch->Visible = (MathTriangleOrientation(EyeX,  EyeY,  RightX, RightY, PatchCenterX, PatchCenterY) < 0) &&
					 (MathTriangleOrientation(LeftX, LeftY, EyeX,   EyeY,   PatchCenterX, PatchCenterY) < 0);
	*/

	struct Vector3f Center;

	Vector3fSet(&Center, Patch->World.x + PATCH_SIZE * 0.5f, 
						 (float)Patch->HeightMap[(uint32)(Patch->World.y * PATCH_MAP_SIZE + Patch->World.x)],
						 Patch->World.y + PATCH_SIZE * 0.5f);

	Patch->Visible = FrustumCheckPoint(Frustum, &Center);
}

/// Create an approximate mesh
void PatchTessellate(struct PatchType * Patch, struct TrianglePoolType * TrianglePool, struct Vector3f * Target)
{
	// Split each of the base triangles
	Patch->CurrentVariance = Patch->VarianceLeft;
	PatchRecursTessellate(	Patch,
							TrianglePool,
							&Patch->BaseLeft,
							(int32)Patch->World.x,				(int32)Patch->World.y + PATCH_SIZE,
							(int32)Patch->World.x + PATCH_SIZE,	(int32)Patch->World.y,
							(int32)Patch->World.x,				(int32)Patch->World.y,
							1,
							Target);
					
	Patch->CurrentVariance = Patch->VarianceRight;
	PatchRecursTessellate(	Patch,
							TrianglePool,
							&Patch->BaseRight,
							(int32)Patch->World.x+PATCH_SIZE,	(int32)Patch->World.y,
							(int32)Patch->World.x,				(int32)Patch->World.y+PATCH_SIZE,
							(int32)Patch->World.x+PATCH_SIZE,	(int32)Patch->World.y+PATCH_SIZE,
							1,
							Target);
}

/// Render the mesh
void PatchRender(struct PatchType * Patch)
{
	// Store old matrix
	glPushMatrix();
	
	// Translate the patch to the proper world coordinates
	glTranslatef((GLfloat)Patch->World.x, 0, (GLfloat)Patch->World.y);
	glBegin(GL_TRIANGLES); // todo: improve this..
		
		PatchRecursRender (	Patch,
			&Patch->BaseLeft,
			0,				PATCH_SIZE,
			PATCH_SIZE,		0,
			0,				0);
		
		PatchRecursRender(	Patch,
			&Patch->BaseRight,
			PATCH_SIZE,		0,
			0,				PATCH_SIZE,
			PATCH_SIZE,		PATCH_SIZE);
	
	glEnd();
	
	// Restore the matrix
	glPopMatrix();
}

/// Split a single Triangle and link it into the mesh
void PatchSplit(struct TrianglePoolType * TrianglePool, struct TriangleNode * Triangle)
{
	// We are already split, no need to do it again.
	if (Triangle->LeftChild)
		return;

	// If this triangle is not in a proper diamond, force split our base neighbor
	if (Triangle->BaseNeighbor && (Triangle->BaseNeighbor->BaseNeighbor != Triangle))
		PatchSplit(TrianglePool, Triangle->BaseNeighbor);

	// Create children and link into mesh
	Triangle->LeftChild  = TrianglePoolAllocate(TrianglePool);
	Triangle->RightChild = TrianglePoolAllocate(TrianglePool);

	// If creation failed, just exit
	if (!Triangle->LeftChild )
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
			Triangle->LeftNeighbor->BaseNeighbor = Triangle->LeftChild;
		else if (Triangle->LeftNeighbor->LeftNeighbor == Triangle)
			Triangle->LeftNeighbor->LeftNeighbor = Triangle->LeftChild;
		else if (Triangle->LeftNeighbor->RightNeighbor == Triangle)
			Triangle->LeftNeighbor->RightNeighbor = Triangle->LeftChild;
		else
			;// Illegal Left Neighbor!
	}

	// Link our Right Neighbor to the new children
	if (Triangle->RightNeighbor != NULL)
	{
		if (Triangle->RightNeighbor->BaseNeighbor == Triangle)
			Triangle->RightNeighbor->BaseNeighbor = Triangle->RightChild;
		else if (Triangle->RightNeighbor->RightNeighbor == Triangle)
			Triangle->RightNeighbor->RightNeighbor = Triangle->RightChild;
		else if (Triangle->RightNeighbor->LeftNeighbor == Triangle)
			Triangle->RightNeighbor->LeftNeighbor = Triangle->RightChild;
		else
			;// Illegal Right Neighbor!
	}

	// Link our Base Neighbor to the new children
	if (Triangle->BaseNeighbor != NULL)
	{
		if ( Triangle->BaseNeighbor->LeftChild )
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
		// An edge triangle, trivial case.
		Triangle->LeftChild->RightNeighbor = NULL;
		Triangle->RightChild->LeftNeighbor = NULL;
	}
}

// Tessellate a Patch.
// Will continue to split until the variance metric is met.
//
void PatchRecursTessellate(  struct PatchType * Patch,
						     struct TrianglePoolType * TrianglePool,
							 struct TriangleNode * Triangle,
							 int32 LeftX,  int32 LeftY,
							 int32 RightX, int32 RightY,
							 int32 ApexX,  int32 ApexY,
							 int32 Node,
							 struct Vector3f * Target)
{
	float TriVariance;
	int32 CenterX = (LeftX + RightX) >> 1; // Compute X coordinate of center of Hypotenuse
	int32 CenterY = (LeftY + RightY) >> 1; // Compute Y coord...

	if (Node < (1 << PATCH_VARIANCE_DEPTH))
	{
		// Extremely slow distance metric (sqrt is used)
		// Replace this with a faster one!
		float Distance = 1.0f + sqrtf( sqr((float)CenterX - Target->x) +
									   sqr((float)CenterY - Target->z) );
		
		// Egads!  A division too?  What's this world coming to!
		// This should also be replaced with a faster operation
		TriVariance = ((float)Patch->CurrentVariance[Node] * PATCH_MAP_SIZE * 2) / Distance;	// Take both distance and variance into consideration
	}

	if ( (Node >= (1 << PATCH_VARIANCE_DEPTH)) ||	// IF we do not have variance info for this node, then we must have gotten here by splitting, so continue down to the lowest level
		 (TriVariance > PatchFrameVariance))		// OR if we are not below the variance tree, test for variance
	{
		// Split this triangle
		PatchSplit(TrianglePool, Triangle);
		
		if (Triangle->LeftChild &&										// If this triangle was split, try to split it's children as well
			((abs(LeftX - RightX) >= 3) || (abs(LeftY - RightY) >= 3)))	// Tessellate all the way down to one vertex per height field entry
		{
			PatchRecursTessellate(Patch, TrianglePool, Triangle->LeftChild,  ApexX,  ApexY, LeftX, LeftY, CenterX, CenterY, Node << 1, Target);
			PatchRecursTessellate(Patch, TrianglePool, Triangle->RightChild, RightX, RightY, ApexX, ApexY, CenterX, CenterY, 1 + (Node << 1), Target);
		}
	}
}

/// Render the tree
void PatchRecursRender(struct PatchType * Patch, struct TriangleNode * Triangle, int32 LeftX, int32 LeftY, int32 RightX, int32 RightY, int32 ApexX, int32 ApexY )
{
	if ( Triangle->LeftChild )					// All non-leaf nodes have both children, so just check for one
	{
		int32 CenterX = (LeftX + RightX) >> 1;	// Compute X coordinate of center of Hypotenuse
		int32 CenterY = (LeftY + RightY) >> 1;	// Compute Y coord...

		PatchRecursRender(Patch, Triangle->LeftChild, ApexX, ApexY, LeftX, LeftY, CenterX, CenterY);
		PatchRecursRender(Patch, Triangle->RightChild, RightX, RightY, ApexX, ApexY, CenterX, CenterY);
	}
	else									// A leaf node!  Output a triangle to be rendered.
	{
		GLfloat LeftZ  = Patch->HeightMap[(LeftY  * PATCH_MAP_SIZE) + LeftX ];
		GLfloat RightZ = Patch->HeightMap[(RightY * PATCH_MAP_SIZE) + RightX];
		GLfloat ApexZ  = Patch->HeightMap[(ApexY  * PATCH_MAP_SIZE) + ApexX ];

		// Perform lighting calculations if requested.
		/*if (gDrawMode == DRAW_USE_LIGHTING)
		{
			float v[3][3];
			float out[3];
			
			// Create a vertex normal for this triangle.
			// NOTE: This is an extremely slow operation for illustration purposes only.
			//       You should use a texture map with the lighting pre-applied to the texture.
			v[0][0] = (GLfloat) leftX;
			v[0][1] = (GLfloat) leftZ;
			v[0][2] = (GLfloat) leftY;
			
			v[1][0] = (GLfloat) rightX;
			v[1][1] = (GLfloat) rightZ ;
			v[1][2] = (GLfloat) rightY;
			
			v[2][0] = (GLfloat) apexX;
			v[2][1] = (GLfloat) apexZ ;
			v[2][2] = (GLfloat) apexY;
			
			calcNormal( v, out );
			glNormal3fv( out );
		}*/

		// Perform polygon coloring based on a height sample
		float fColor = (60.0f + LeftZ) / 256.0f;
		if ( fColor > 1.0f )  fColor = 1.0f;

		// Output the LEFT VERTEX for the triangle
		glVertex3f((GLfloat)LeftX,
				   (GLfloat)LeftZ,
				   (GLfloat)LeftY);

		//if ( gDrawMode == DRAW_USE_TEXTURE ||	// Gaurad shading based on height samples instead of light normal
		//	 gDrawMode == DRAW_USE_FILL_ONLY )
		//{
			fColor = (60.0f + RightZ) / 256.0f;
			if ( fColor > 1.0f )  fColor = 1.0f;
			glColor3f( fColor, fColor, fColor );
		//}

		// Output the RIGHT VERTEX for the triangle
		glVertex3f((GLfloat)RightX,
				   (GLfloat)RightZ,
				   (GLfloat)RightY);


		//if ( gDrawMode == DRAW_USE_TEXTURE ||	// Gaurad shading based on height samples instead of light normal
		//	 gDrawMode == DRAW_USE_FILL_ONLY )
		//{
			fColor = (60.0f + ApexZ) / 256.0f;
			if ( fColor > 1.0f )  fColor = 1.0f;
			glColor3f( fColor, fColor, fColor );
		//}*/

		// Output the APEX VERTEX for the triangle
		glVertex3f((GLfloat)ApexX,
				   (GLfloat)ApexZ,
				   (GLfloat)ApexY );

		// Actual number of rendered triangles...
		TriangleRenderCount++;
	}
}

// Computes Variance over the entire tree. Does not examine node relationships
//
uint8 PatchRecursComputeVariance(struct PatchType * Patch,
								 int32 LeftX, int32 LeftY, uint8 LeftZ,
								 int32 RightX, int32 RightY, uint8 RightZ,
								 int32 ApexX, int32 ApexY, uint8 ApexZ,
								 int32 Node)
{
	//        /|\
	//      /  |  \
	//    /    |    \
	//  /      |      \
	//  ~~~~~~~*~~~~~~~  <-- Compute the X and Y coordinates of '*'
	//
	int32 CenterX = (LeftX + RightX) >> 1;		// Compute X coordinate of center of Hypotenuse
	int32 CenterY = (LeftY + RightY) >> 1;		// Compute Y coord...
	uint8 Variance;

	// Get the height value at the middle of the Hypotenuse
	uint8 CenterZ  = Patch->HeightMap[(CenterY * PATCH_MAP_SIZE) + CenterX];

	// Variance of this triangle is the actual height at it's hypotenuse midpoint minus the interpolated height
	// Use values passed on the stack instead of re-accessing the Height Field
	Variance = abs((int32)CenterZ - (((int32)LeftZ + (int32)RightZ) >> 1));

	// Since we're after speed and not perfect representations,
	// only calculate variance down to an 8x8 block
	if ((abs(LeftX - RightX) >= 8) || (abs(LeftY - RightY) >= 8))
	{
		// Final Variance for this node is the max of it's own variance and that of it's children.
		Variance = max(Variance, PatchRecursComputeVariance(Patch, ApexX, ApexY, ApexZ, LeftX, LeftY, LeftZ, CenterX, CenterY, CenterZ, Node << 1));
		Variance = max(Variance, PatchRecursComputeVariance(Patch, RightX, RightY, RightZ, ApexX, ApexY, ApexZ, CenterX, CenterY, CenterZ, 1 + (Node << 1)));
	}

	// Store the final variance for this node.  Note Variance is never zero.
	if (Node < (1 << PATCH_VARIANCE_DEPTH))
	{
		Patch->CurrentVariance[Node] = 1 + Variance;
	}

	return Variance;
}

void PatchDebugTriangles(char * Str)
{
	// sprintf(Str, "Patch Triangle Count: %d", TriangleRenderCount);
	TriangleRenderCount = 0;
}