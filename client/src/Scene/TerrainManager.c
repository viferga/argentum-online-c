////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Scene/TerrainManager.h>
#include <System/IOHelper.h>
#include <System/Memory/General.h>
#include <Graphics/Device.h> //todo: remove this

////////////////////////////////////////////////////////////
// Internal Data
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Terrain list structure
//		Each index will have one of nine maps belonging
//		to the world map. (e.g):
//
//		0  1  2
//		3  4  5
//		6  7  8
//
//		The 4th index is the current block, the 1, 3, 5
//		and 7 indices are potential blocks. The system caches
//		the maps to generate a dynamic continuous world.
////////////////////////////////////////////////////////////

struct TerrainType * TerrainBlock[9];
uint32				 TerrainBlockSize;
uint32				 TerrainBlockWidth;
uint32				 TerrainBlockHeight;

////////////////////////////////////////////////////////////
// Terrain block index structure
//		By each file (.map) there is a position on an array
//		that specifies the real position on the world map.
//		The world map is delimited by the size of terrain
//		block width and height. (e.g):
//
//		TerrainBlockWidth = 4; TerrainBlockHeight = 4;
//
//		11	 1	 2	 9
//		 6	 5	 7	 8
//		 3	10	 0	15
//		 4	14	12	13
//
//		So, for example, 4.map will be in the position 12,
//		near to 3 (pos: 8), 10 (pos: 9) and 14 (pos: 13)
////////////////////////////////////////////////////////////

uint32 * TerrainBlockIndices = NULL;
bool	 TerrainIndexUpdated = true;

////////////////////////////////////////////////////////////
/// Save the terrain indices
////////////////////////////////////////////////////////////
void TerrainIndexSave()
{
	FILE * File;

	if (fopen(&File, "data/terrain/terrain_index.raw", "wb+"))
	{
		fwrite(&TerrainBlockSize,   sizeof(uint32), 1, File);
		fwrite(&TerrainBlockWidth,  sizeof(uint32), 1, File);
		fwrite(&TerrainBlockHeight, sizeof(uint32), 1, File);
		fwrite(TerrainBlockIndices, sizeof(uint32), TerrainBlockWidth * TerrainBlockHeight, File);
		fclose(File);
	}
}

////////////////////////////////////////////////////////////
/// Initialize the terrain manager
////////////////////////////////////////////////////////////
bool TerrainManagerInitialize()
{
	// Initialize terrains indices
	if (TerrainBlockIndices == NULL)
	{
		FILE * File;

		if (!fopen(&File, "data/terrain/terrain_index.raw", "rb"))
		{
			return false;
		}

		fread(&TerrainBlockSize, sizeof(uint32), 1, File);

		fread(&TerrainBlockWidth, sizeof(uint32), 1, File);

		fread(&TerrainBlockHeight, sizeof(uint32), 1, File);

		TerrainBlockIndices = (uint32*)Allocate(TerrainBlockWidth * TerrainBlockHeight * sizeof(uint32));

		fread(TerrainBlockIndices, sizeof(uint32), TerrainBlockWidth * TerrainBlockHeight, File);

		// Close the file
		fclose(File);
	}
	
	return true;
}

////////////////////////////////////////////////////////////
/// Destroy the terrain manager
////////////////////////////////////////////////////////////
void TerrainManagerDestroy()
{
	uint32 i;

	// Delete the terrain block indices
	if (TerrainBlockIndices)
	{
		if (!TerrainIndexUpdated)
		{
			TerrainIndexSave();
		}
		Deallocate(TerrainBlockIndices);
	}


	// Delete any loaded terrain
	for (i = 0; i < 9; ++i) {
		if (TerrainBlock[i] != NULL) {
			TerrainDestroy(TerrainBlock[i]);
			Deallocate(TerrainBlock[i]);
		}
	}
}

////////////////////////////////////////////////////////////
/// Load dynamically a terrain
////////////////////////////////////////////////////////////
bool TerrainManagerLoad(uint32 Index)
{
	char FilePath[0xFF];

	//#if TERRAIN_LOAD_MODE == TERRAIN_LOAD_FROM_FILE
	sprintf(FilePath, "data/terrain/%d.raw", Index);
	//Debug
	TerrainBlock[TerrainBlockIndices[Index]] = (struct TerrainType*)Allocate(sizeof(struct TerrainType));
	TerrainLoadFromFile(TerrainBlock[TerrainBlockIndices[Index]], FilePath, TerrainBlockSize);

	//#elif TERRAIN_LOAD_MODE == TERRAIN_LOAD_FROM_MEMORY
	//	TerrainLoadFromMemory();
	//#else
	//#	error No terrain loading method defined
	//#endif

	return TerrainCreate(TerrainBlock[TerrainBlockIndices[Index]]);
}

////////////////////////////////////////////////////////////
/// Save in a file or memory dynamically a terrain
////////////////////////////////////////////////////////////
bool TerrainManagerSave(uint32 Index)
{

	return true;
}

////////////////////////////////////////////////////////////
/// Render the terrain block
////////////////////////////////////////////////////////////
void TerrainManagerRender(struct CameraType * Camera)
{
	// DEBUG: render the player
   /* //glActiveTextureARB(GL_TEXTURE0_ARB);
    //glEnable(GL_TEXTURE_2D);
    //glBindTexture(GL_TEXTURE_2D, g_ballColorMapTexture);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    glPushMatrix();

	LightDirection[0] = Scene->Camera->ZAxis.x;
    LightDirection[1] = Scene->Camera->ZAxis.y;
    LightDirection[2] = Scene->Camera->ZAxis.z;

    glLightfv(GL_LIGHT0, GL_POSITION, LightDirection);

    glMultMatrixf( getWorldMatrix()[0][0]);
    gluSphere(g_pQuadricObj, BALL_RADIUS, BALL_SLICES, BALL_STACKS);   
    glPopMatrix();

    glDisable(GL_LIGHT0);
    glDisable(GL_LIGHTING);

    glActiveTextureARB(GL_TEXTURE0_ARB);
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);   */

	// Light values and coordinates
	/*GLfloat  whiteLight[]    = { 0.45f,  0.45f, 0.45f, 1.0f };
	GLfloat  ambientLight[]  = { 0.25f,  0.25f, 0.25f, 1.0f };
	GLfloat  diffuseLight[]  = { 0.50f,  0.50f, 0.50f, 1.0f };
	GLfloat	 lightPos[]      = { 0.00f,300.00f, 0.00f, 0.0f };*/

	// Reset coordinate system
	/*glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	
	{
		// Produce the perspective projection
		double  left;
		double  right;
		double  bottom;
		double  top;
		
		right = 1.0f * tan( gFovX/2.0 * MATH_PI/180.0f );
		top = right / (1024.0f/768.0f);
		bottom = -top;
		left = -right;
		glFrustum(left, right, bottom, top, 1.0f, 2500.0f);
	}*/

	//glEnable(GL_DEPTH_TEST);	// Hidden surface removal
	//glFrontFace(GL_CCW);		// Counter clock-wise polygons face out
	//glEnable(GL_CULL_FACE);		// Cull back-facing triangles
	
	// Setup and enable light 0
	/*glLightModelfv(GL_LIGHT_MODEL_AMBIENT,ambientLight);
	glLightfv(GL_LIGHT0,GL_AMBIENT,ambientLight);
	glLightfv(GL_LIGHT0,GL_DIFFUSE,diffuseLight);
	glLightfv(GL_LIGHT0,GL_POSITION,lightPos);
	glEnable(GL_LIGHT0);*/

		glDisable(GL_LIGHTING);
		glDisable(GL_TEXTURE_2D);
		glDisable(GL_TEXTURE_GEN_S);
		glDisable(GL_TEXTURE_GEN_T);
		glPolygonMode(GL_FRONT, GL_LINE);

	// Enable color tracking
	//glEnable(GL_COLOR_MATERIAL);
	
	// Set Material properties to follow glColor values
	//glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

	// Set the color for the landscape
	//glMaterialfv( GL_FRONT, GL_AMBIENT_AND_DIFFUSE, whiteLight );

	/*glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();*/

	// Rotate to the Camera Rotation angle
	/*glRotatef(gCameraRotation[0], 1.f, 0.f, 0.f);
	glRotatef(gCameraRotation[1], 0.f, 1.f, 0.f);

	// Move to the Camera Position
	glTranslatef(-gViewPosition[0], -gViewPosition[1] , -gViewPosition[2]);

	gClipAngle = gCameraRotation[1];*/

	/*glTranslatef(0.f, gCameraPosition[1], gCameraPosition[2]);

	// Rotate to the Camera Rotation angle
	glRotatef(gCameraRotation[0], 1.f, 0.f, 0.f);
	glRotatef(gCameraRotation[1], 0.f, 1.f, 0.f);
	//glRotatef(gCameraRotation[2], 0.f, 0.f, 1.f);

	// Adjust the origin to be the center of the map...
	glTranslatef(-((GLfloat) 1024 * 0.5f), 0.f, -((GLfloat) 1024 * 0.5f));
	
	gClipAngle = -gAnimateAngle;*/

	TerrainReset(TerrainBlock[0], Camera);
	TerrainTessellate(TerrainBlock[0], Camera);
	TerrainRender(TerrainBlock[0]);

	/*glPopMatrix();

	glPolygonMode(GL_FRONT, GL_FILL);

	// update..

	if (gCameraRotation[1] >= 360.0f)
		gCameraRotation[1] = 0.0f;

	gCameraRotation[1] += 0.8f;
	

	gViewPosition[0] += 5.0f * sinf( gCameraRotation[1] * MATH_RADIAN );
	gViewPosition[2] -= 5.0f * cosf( gCameraRotation[1] * MATH_RADIAN );

	if ( gViewPosition[0] > PATCH_MAP_SIZE ) gViewPosition[0] = PATCH_MAP_SIZE;
	if ( gViewPosition[0] < 0) gViewPosition[0] = 0;

	if ( gViewPosition[2] > PATCH_MAP_SIZE ) gViewPosition[2] = PATCH_MAP_SIZE;
	if ( gViewPosition[2] < 0) gViewPosition[2] = 0;

	gViewPosition[1] = (PATCH_MULT_SCALE * TerrainBlock[0]->HeightMap[(int)gViewPosition[0] + ((int)gViewPosition[2] * PATCH_MAP_SIZE)]) + 4.0f;
*/}