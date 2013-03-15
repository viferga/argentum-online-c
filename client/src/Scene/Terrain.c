#include <Scene/Terrain.h>
#include <Graphics/Device.h> //todo: remove this
#include <System/Memory/General.h>

extern float PatchFrameVariance;

struct TerrainType * TerrainCreate(struct Vector3f * Scale)
{
	struct TerrainType * Terrain;

	// Perform some bounds checking on the define statements
	if (PATCH_DESIRED_TRIANGLES > PATCH_POOL_SIZE)
		return NULL;

	if (PATCH_POOL_SIZE < 100)
		return NULL;

	// Allocate object
	Terrain = (struct TerrainType*)Allocate(sizeof(struct TerrainType));

	// Set terrain scale
	Vector3fCopy(&Terrain->Scale, Scale);

	return Terrain;
}

void TerrainInitialize(struct TerrainType * Terrain)
{
	struct PatchType * Patch;
	uint32 x, y;

	// Initialize all terrain patches
	for (y = 0; y < PATCHES_PER_SIDE; y++)
	{
		for (x = 0; x < PATCHES_PER_SIDE; x++)
		{
			Patch = &(Terrain->Patches[y][x]);

			PatchCreate(Patch, x * PATCH_SIZE, y * PATCH_SIZE,
							   x * PATCH_SIZE, y * PATCH_SIZE,
							   Terrain->HeightMap);

			PatchComputeVariance(Patch);
		}
	}
}

void TerrainDestroy(struct TerrainType * Terrain)
{
	Deallocate(Terrain->HeightMap);

	// ..
}

float TerrainGetHeight(struct TerrainType * Terrain, uint32 x, uint32 y)
{
	if (x < PATCH_MAP_SIZE && y < PATCH_MAP_SIZE)
	{
		return (float)Terrain->HeightMap[y * PATCH_MAP_SIZE + x] * Terrain->Scale.y;
	}
	else
	{
		return 0.0f;
	}
}

void TerrainAttachCamera(struct TerrainType * Terrain, struct CameraType * Camera)
{
	Terrain->ViewPoint = Camera;
}

void TerrainReset(struct TerrainType * Terrain)
{
	// Perform simple visibility culling on entire patches
	//   - Define a triangle set back from the camera by one patch size, following the angle of the frustum
	//   - A patch is visible if it's center point is included in the angle: Left, Eye, Right
	//   - This visibility test is only accurate if the camera cannot look up or down significantly

	int32 x, y;
	struct PatchType * Patch;

	// Set the next deallocate triangle pointer back to the beginning
	Terrain->TrianglePool.TriangleCount = 0;

	// Reset rendered triangle count
	//TrianglesRendered = 0;

	// Go through the patches performing resets, compute variances, and linking.
	for (y = 0; y < PATCHES_PER_SIDE; y++)
	{
		for (x = 0; x < PATCHES_PER_SIDE; x++)
		{
			Patch = &(Terrain->Patches[y][x]);
			
			// Reset the patch
			PatchReset(Patch);
			PatchSetVisibility(Patch, &Terrain->ViewPoint->Frustum);
			
			// Check to see if this patch has been deformed since last frame
			// If so, recompute the varience tree for it
			if (Patch->VarianceDirty)
				PatchComputeVariance(Patch);

			if (Patch->Visible)
			{
				// Link all the patches together.
				if (x > 0)
					Patch->BaseLeft.LeftNeighbor = &Terrain->Patches[y][x - 1].BaseRight;
				else
					Patch->BaseLeft.LeftNeighbor = NULL;		// Link to bordering Landscape here..

				if (x < (PATCHES_PER_SIDE - 1))
					Patch->BaseRight.LeftNeighbor = &Terrain->Patches[y][x + 1].BaseLeft;
				else
					Patch->BaseRight.LeftNeighbor = NULL;		// Link to bordering Landscape here..

				if (y > 0)
					Patch->BaseLeft.RightNeighbor = &Terrain->Patches[y - 1][x].BaseRight;
				else
					Patch->BaseLeft.RightNeighbor = NULL;		// Link to bordering Landscape here..

				if (y < (PATCHES_PER_SIDE - 1))
					Patch->BaseRight.RightNeighbor = &Terrain->Patches[y + 1][x].BaseLeft;
				else
					Patch->BaseRight.RightNeighbor = NULL;	// Link to bordering Landscape here..
			}
		}
	}
}

void TerrainTessellate(struct TerrainType * Terrain)
{
	// Perform Tessellation
	uint32 Count;
	struct PatchType * Patch = &Terrain->Patches[0][0];

	for (Count = 0; Count < PATCHES_PER_SIDE * PATCHES_PER_SIDE; Count++, Patch++)
	{
		if (Patch->Visible)
		{
			PatchTessellate(Patch, &Terrain->TrianglePool, &Terrain->ViewPoint->Target);
		}
	}
}

void TerrainRender(struct TerrainType * Terrain)
{
	// Light values and coordinates
	GLfloat  whiteLight[]    = { 0.45f,  0.45f, 0.45f, 1.0f };
	GLfloat  ambientLight[]  = { 0.25f,  0.25f, 0.25f, 1.0f };
	GLfloat  diffuseLight[]  = { 0.50f,  0.50f, 0.50f, 1.0f };
	GLfloat	 lightPos[]      = { 0.00f,300.00f, 0.00f, 0.0f };

	uint32 Count;
	struct PatchType * Patch = &Terrain->Patches[0][0];

	glPushMatrix();

	// Scale the terrain by the terrain scale specified at compile time
	glScalef(Terrain->Scale.x, Terrain->Scale.y, Terrain->Scale.z);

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
	glMaterialfv( GL_FRONT, GL_AMBIENT_AND_DIFFUSE, whiteLight );

	for (Count = 0; Count < PATCHES_PER_SIDE * PATCHES_PER_SIDE; Count++, Patch++)
	{
		if (Patch->Visible)
		{
			PatchRender(Patch);
		}
	}

	// Check to see if we got close to the desired number of triangles
	// Adjust the frame variance to a better value
	if (Terrain->TrianglePool.TriangleCount != PATCH_DESIRED_TRIANGLES)
		PatchFrameVariance += ((float)Terrain->TrianglePool.TriangleCount - (float)PATCH_DESIRED_TRIANGLES) / (float)PATCH_DESIRED_TRIANGLES;

	// Bounds checking
	if (PatchFrameVariance < 0)
		PatchFrameVariance = 0;

	glPopMatrix();
}

void TerrainUpdate(struct TerrainType * Terrain, float ElapsedTime)
{
	TerrainReset(Terrain);
	TerrainTessellate(Terrain);
}
