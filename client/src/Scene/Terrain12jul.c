////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Terrain/Terrain.h>
#include <Terrain/Camera.h>
#include <Terrain/Frustum.h>
#include <Graphics/OpenGLHelper.h>
#include <Graphics/TextureLoader.h>
#include <Graphics/Font.h>
#include <Window/Window.h>
#include <System/IOHelper.h>

#ifdef DEBUG
	char CameraText[0xFF] = {{0}};
	struct CameraType * TerrainCamera = NULL;
	vec4_t TerrainAmbientLight;
	vec4_t TerrainLightColor;
	vec4_t TerrainLightPos;
	//vec3_t UserPos = { 0.0, 0.0, 0.0 };
#endif

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

struct EntityType * TerrainCreate(/*vec3_t * Position*/)
{
	struct EntityType * Entity = EntityCreate(ENTITY_TERRAIN/*, Position*/);

	if (Entity == NULL)
		return NULL;
	
	Entity->Attr.Terrain = (struct TerrainType*)malloc(sizeof(struct TerrainType));

	if (Entity->Attr.Terrain == NULL)
	{
		EntityDestroy(Entity);
		return NULL;
	}

	memset(Entity->Attr.Terrain, 0, sizeof(struct TerrainType));

	return Entity;
}

bool TerrainInitialize(struct TerrainType * Terrain, UInt32 Method, UInt32 Width, UInt32 Height, char * Path)
{
	if (Terrain == NULL)
		return false;

	// Normals are not computed yet
	Terrain->ComputedNormals = false;

	// Create the camera
	TerrainCamera = (struct CameraType*)malloc(sizeof(struct CameraType));

	if (!TerrainCamera)
		return false;

	// Initialize the camera
	CameraInitialize(TerrainCamera);

	// Set terrain stuff
	TerrainCamera->MaxForwardVelocity	= 50.0f;
	TerrainCamera->MaxHeadingRate		= 360.0f;
	TerrainCamera->MaxPitchRate			= 360.0f;
	TerrainCamera->HeadingDegrees		= 0.0f;

	// Initialize the camera rotation and position
	CameraChangeHeading(TerrainCamera, 180.0f);
	CameraChangePitch(TerrainCamera, 40.0f);
	CameraChangePosition(TerrainCamera, 0.0f, -10.0f, 0.0f);

	// Set terrain lights
	//vec4_set(
	//glVector4fSet(&TerrainAmbientLight, 0.5f, 0.5f, 0.5f, 1.0f);
	//glVector4fSet(&TerrainLightColor, 0.5f, 0.5f, 0.5f, 1.0f);
	//glVector4fSet(&TerrainLightPos, -0.2f, 0.3f, -1.0f, 0.0f);

	// Create the height map
	if (!TerrainLoad(Terrain, Method, Width, Height, Path))
		return false;

	// Normalize the height of the height map
	TerrainHeightMapNormalize(Terrain);

	// Calculate the normals for the terrain data
	if (!TerrainCalculateNormals(Terrain))
		return false;

	// Calculate the texture coordinates
	TerrainCalculateTextureCoordinates(Terrain);

	// Initialize the vertex array that will hold the geometry for the terrain
	if (!TerrainGenerateBuffers(Terrain))
		return false;

	return true;
}

bool TerrainDestroy(struct TerrainType * Terrain)
{
	if (Terrain == NULL)
		return true;

	// Delete the camera
	Delete(TerrainCamera);

	// Delete height map
	Delete(Terrain->HeightMap);

	// Delete the vertices
	Delete(Terrain->Vertices);

	// Delete texture atlas


	// Delete the terrain
	Delete(Terrain);

	return true;
}

bool TerrainLoad(struct TerrainType * Terrain, UInt32 Method, UInt32 Width, UInt32 Height, char * Path)
{
	switch (Method)
	{
		case TERRAIN_LOAD_DEFAULT :		///< Generate a defaul terrain
		{
			return TerrainHeightMapGenerate(Terrain, Width, Height);
		}

		case TERRAIN_LOAD_TEXTURE :		///< Load an heightmap from a texture
		{
			if (Path != NULL)
				return TerrainHeightMapLoadTexture(Terrain, Path);

			break;
		}

		case TERRAIN_LOAD_FILE :		///< Load the terrain from a file
		{
			if (Path != NULL)
				return TerrainHeightMapLoadFile(Terrain, Path);
			
			break;
		}
	}

	return false;
}

bool TerrainHeightMapGenerate(struct TerrainType * Terrain, UInt32 Width, UInt32 Height)
{
	UInt32 Index, i, j;

	// Get the terrain size
	Terrain->Width = Width;
	Terrain->Height = Height;

	// Create the structure to hold the height map data
	Terrain->HeightMap = (struct VertexType*)malloc(sizeof(struct VertexType) * Terrain->Width * Terrain->Height);

	if (!Terrain->HeightMap)
		return false;

	// Set the memory of the height map
	memset(Terrain->HeightMap, 0, sizeof(struct VertexType) * Terrain->Width * Terrain->Height);

	// Initialize the position in the Texture buffer
	for (j = 0; j < Terrain->Height; j++)
	{
		for (i = 0; i < Terrain->Width; i++)
		{			
			Index = (Terrain->Height * j) + i;

			vec3_set_ex(Terrain->HeightMap[Index].Position, (double)i, 0.0f, (double)j);
			//Vector3fSet(&Terrain->HeightMap[Index].Position, (float)i, 0.0f, (float)j);
		}
	}

	return true;
}

bool TerrainHeightMapLoadFile(struct TerrainType * Terrain, char * Path)
{
	return false;
}

bool TerrainHeightMapLoadTexture(struct TerrainType * Terrain, char * Path)
{
	UInt32 Index, i, j;
	struct Texture HeightMapTex;

	// Load the texture
	if (!TextureLoadFromFile(Path, &HeightMapTex))
		return false;

	// Get the terrain size
	Terrain->Width = HeightMapTex.Width;
	Terrain->Height = HeightMapTex.Height;

	// Create the structure to hold the height map data
	Terrain->HeightMap = (struct VertexType*)malloc(sizeof(struct VertexType) * Terrain->Width * Terrain->Height);

	if (!Terrain->HeightMap)
	{
		// Delete memory
		Delete(HeightMapTex.Pixels);
		return false;
	}

	// Set the memory of the height map
	memset(Terrain->HeightMap, 0, sizeof(struct VertexType) * Terrain->Width * Terrain->Height);

	// Initialize the position in the texture buffer
	for (j = 0; j < Terrain->Height; j++)
	{
		for (i = 0; i < Terrain->Width; i++)
		{			
			Index = (Terrain->Height * j) + i;

			// float h = height * (((float)HeightMapTex.Pixels[Index].r / 255.0f) - 0.5f); // height = parameter

			vec3_set_ex(Terrain->HeightMap[Index].Position, (double)i, (double)HeightMapTex.Pixels[Index].r, (double)j);
			//Vector3fSet(&Terrain->HeightMap[Index].Position, (float)i, (float)HeightMapTex.Pixels[Index].r, (float)j);
		}
	}
	
	// Delete memory
	Delete(HeightMapTex.Pixels);

	return true;
}

void TerrainHeightMapNormalize(struct TerrainType * Terrain)
{
	UInt32 i, j;

	for (j = 0; j < Terrain->Height; j++)
	{
		for (i = 0; i < Terrain->Width; i++)
		{
			Terrain->HeightMap[(Terrain->Height * j) + i].Position[1] /= TERRAIN_NORMALIZATION_FACTOR;
		}
	}
}

bool TerrainCalculateNormals(struct TerrainType * Terrain)
{
	UInt32 i, j, Count;
	Int32 Index[4];
	vec3_t Normals, Vertex[3], Vector[2], Summation;

	if (Terrain->ComputedNormals)
		return true;

	Normals = (vec3_t*)malloc(sizeof(vec3_t) * (Terrain->Height - 1) * (Terrain->Width - 1));

	// Create a temporary array to hold the un-normalized normal vectors
	if (!Normals)
		return false;

	// Go through all the faces in the mesh and calculate their normals
	for (j = 0; j < (Terrain->Height - 1); j++)
	{
		for (i = 0; i < (Terrain->Width - 1); i++)
		{
			Index[0] = (j * (Terrain->Height - 1)) + i;
			Index[1] = (j * Terrain->Height) + i;
			Index[2] = (j * Terrain->Height) + (i+1);
			Index[3] = ((j+1) * Terrain->Height) + i;

			vec3_set_null(Vertex[0]);
			vec3_set_null(Vertex[1]);
			vec3_set_null(Vertex[2]);

			// Get three vertices from the face
			if (Index[1] > 0)
				vec3_set(Terrain->HeightMap[Index[1]].Position, Vertex[0]);
				//Vector3fCopy(&Vertex[0], &Terrain->HeightMap[Index[1]].Position);

			if (Index[1] > 0)
				vec3_set(Terrain->HeightMap[Index[2]].Position, Vertex[1]);
				//Vector3fCopy(&Vertex[1], &Terrain->HeightMap[Index[2]].Position);

			if (Index[1] > 0)
				vec3_set(Terrain->HeightMap[Index[3]].Position, Vertex[2]);
				//Vector3fCopy(&Vertex[2], &Terrain->HeightMap[Index[3]].Position);

			// Calculate the two vectors for this face
			vec3_subtract(Vertex[0], Vertex[2], NULL);
			vec3_set(Vertex[0], Vector[0]);
			//Vector3fSubtract(&Vertex[0], &Vertex[2]);
			//Vector3fCopy(&Vector[0], &Vertex[0]);

			vec3_subtract(Vertex[2], Vertex[1], NULL);
			vec3_set(Vertex[2], Vector[1]);
			//Vector3fSubtract(&Vertex[2], &Vertex[1]);
			//Vector3fCopy(&Vector[1], &Vertex[2]);

			// Calculate the cross product of those two vectors to get the un-normalized value for this face normal
			vec3_subtract(Vertex[0], Vertex[2], NULL);
			vec3_set(Vector[0], Normals[Index[0]]);
			//Vector3fCross(&Vector[0], &Vector[1]);
			//Vector3fCopy(&Normals[Index[0]], &Vector[0]);
		}
	}

	// Now go through all the vertices and take an average of each face normal 	
	// that the vertex touches to get the averaged normal for that vertex
	for (j = 0; j < Terrain->Height; j++)
	{
		for (i = 0; i < Terrain->Width; i++)
		{
			// Initialize the summation and count
			vec3_set_null(Summation);
			Count = 0;

			// Bottom left face
			if (((i - 1) >= 0) && ((j - 1) >= 0))
			{
				Index[0] = ((j - 1) * (Terrain->Height - 1)) + (i - 1);

				if (Index[0] > 0)
				{
					Vector3fAdd(&Summation, &Normals[Index[0]]);
					Count++;
				}
			}

			// Bottom right face
			if ((i < (Terrain->Width - 1)) && ((j - 1) >= 0))
			{
				Index[0] = ((j - 1) * (Terrain->Height - 1)) + i;

				if (Index[0] > 0)
				{
					Vector3fAdd(&Summation, &Normals[Index[0]]);
					Count++;
				}
			}

			// Upper left face
			if (((i - 1) >= 0) && (j < (Terrain->Height - 1)))
			{
				Index[0] = (j * (Terrain->Height - 1)) + (i - 1);

				if (Index[0] > 0)
				{
					Vector3fAdd(&Summation, &Normals[Index[0]]);
					Count++;
				}
			}

			// Upper right face
			if ((i < (Terrain->Width - 1)) && (j < (Terrain->Height - 1)))
			{
				Index[0] = (j * (Terrain->Height - 1)) + i;

				if (Index[0] > 0)
				{
					Vector3fAdd(&Summation, &Normals[Index[0]]);
					Count++;
				}
			}

			// Take the average of the faces touching this vertex
			Vector3fDivide(&Summation, (float)Count);
			
			// Get an index to the vertex location in the height map array
			Index[0] = (j * Terrain->Height) + i;

			// Normalize the final shared normal for this vertex and store it in the height map array
			Vector3fNormalize(&Summation);
			Vector3fCopy(&Terrain->HeightMap[Index[0]].Normal, &Summation);
		}
	}

	// Release the temporary normals
	Delete(Normals);

	// Normals are computed
	Terrain->ComputedNormals = true;

	return true;
}

bool TerrainTextureLoad(struct TerrainType * Terrain, char * Path)
{
	return false;
}

void TerrainCalculateTextureCoordinates(struct TerrainType * Terrain)
{

}

bool TerrainGenerateBuffers(struct TerrainType * Terrain)
{
	UInt32 Index[5], i, j;
	float tu, tv;
	UInt32 Size = (Terrain->Height - 1) * (Terrain->Width - 1);

	// Calculate the number of vertices in the terrain mesh
	Terrain->VertexCount = (Terrain->Width - 1) * (Terrain->Height - 1) * 6;

	// Create the vertex array
	Terrain->Vertices = (struct VertexType*)malloc(sizeof(struct VertexType) * Terrain->VertexCount);

	if (!Terrain->Vertices)
		return false;

	// Initialize the index to the vertex buffer
	Index[0] = 0;

	// Load the vertex and index array with the terrain data
	for (j = 0; j < (Terrain->Height - 1); j++)
	{
		for (i = 0; i < (Terrain->Width - 1); i++)
		{
			Index[1] = (Terrain->Height * j) + i;				// Bottom left
			Index[2] = (Terrain->Height * j) + (i + 1);			// Bottom right
			Index[3] = (Terrain->Height * (j + 1)) + i;			// Upper left
			Index[4] = (Terrain->Height * (j + 1)) + (i + 1);	// Upper right

			//printf("%d - %f\n", Index[0],
			//		Vector3fDistance(&Terrain->Vertices[Index[0]].Position, &Terrain->Vertices[Index[1]].Position));

			// Upper left
			tv = Terrain->HeightMap[Index[3]].Texture[1];

			// Modify the texture coordinates to cover the top edge
			if (tv == 1.0f) { tv = 0.0f; }

			//Vector3fCopy(&Terrain->Vertices[Index[0]].Position, &Terrain->HeightMap[Index[3]].Position);
			//Vector2fSet(&Terrain->Vertices[Index[0]].Texture, Terrain->HeightMap[Index[3]].Texture[0], tv);
			//Vector3fCopy(&Terrain->Vertices[Index[0]].Normal, &Terrain->HeightMap[Index[3]].Normal);
			vec3_set(Terrain->HeightMap[Index[3]].Position, Terrain->Vertices[Index[0]].Position);
			vec2_set_ex(Terrain->Vertices[Index[0]].Texture, Terrain->HeightMap[Index[3]].Texture[0], tv);
			vec3_set(Terrain->HeightMap[Index[3]].Normal, Terrain->Vertices[Index[0]].Normal);
			
			Index[0]++;

			// Upper right
			tu = Terrain->HeightMap[Index[4]].Texture[0];
			tv = Terrain->HeightMap[Index[4]].Texture[1];

			// Modify the texture coordinates to cover the top and right edge
			if (tu == 0.0f) { tu = 1.0f; }
			if (tv == 1.0f) { tv = 0.0f; }

			Vector3fCopy(&Terrain->Vertices[Index[0]].Position, &Terrain->HeightMap[Index[4]].Position);
			Vector2fSet(&Terrain->Vertices[Index[0]].Texture, tu, tv);
			Vector3fCopy(&Terrain->Vertices[Index[0]].Normal, &Terrain->HeightMap[Index[4]].Normal);
			Index[0]++;

			// Bottom left
			Vector3fCopy(&Terrain->Vertices[Index[0]].Position, &Terrain->HeightMap[Index[1]].Position);
			Vector2fCopy(&Terrain->Vertices[Index[0]].Texture, &Terrain->HeightMap[Index[1]].Texture);
			Vector3fCopy(&Terrain->Vertices[Index[0]].Normal, &Terrain->HeightMap[Index[1]].Normal);
			Index[0]++;

			// Bottom left
			Vector3fCopy(&Terrain->Vertices[Index[0]].Position, &Terrain->HeightMap[Index[1]].Position);
			Vector2fCopy(&Terrain->Vertices[Index[0]].Texture, &Terrain->HeightMap[Index[1]].Texture);
			Vector3fCopy(&Terrain->Vertices[Index[0]].Normal, &Terrain->HeightMap[Index[1]].Normal);
			Index[0]++;

			// Upper right
			tu = Terrain->HeightMap[Index[4]].Texture[0];
			tv = Terrain->HeightMap[Index[4]].Texture[1];

			// Modify the texture coordinates to cover the top and right edge
			if (tu == 0.0f) { tu = 1.0f; }
			if (tv == 1.0f) { tv = 0.0f; }

			Vector3fCopy(&Terrain->Vertices[Index[0]].Position, &Terrain->HeightMap[Index[4]].Position);
			Vector2fSet(&Terrain->Vertices[Index[0]].Texture, tu, tv);
			Vector3fCopy(&Terrain->Vertices[Index[0]].Normal, &Terrain->HeightMap[Index[4]].Normal);
			Index[0]++;

			// Bottom right
			tu = Terrain->HeightMap[Index[2]].Texture[0];

			// Modify the texture coordinates to cover the right edge
			if (tu == 0.0f) { tu = 1.0f; }

			Vector3fCopy(&Terrain->Vertices[Index[0]].Position, &Terrain->HeightMap[Index[2]].Position);
			Vector2fSet(&Terrain->Vertices[Index[0]].Texture, tu, Terrain->HeightMap[Index[2]].Texture[1]);
			Vector3fCopy(&Terrain->Vertices[Index[0]].Normal, &Terrain->HeightMap[Index[2]].Normal);
			Index[0]++;
		}
	}

	return true;
}

void TerrainSetHeight(struct TerrainType * Terrain, UInt32 x, UInt32 y, float Height)
{
	// Set the height
	Terrain->HeightMap[(Terrain->Height * y) + x].Position[1] = Height;

	Terrain->ComputedNormals = false;
}

float TerrainGetHeight(struct TerrainType * Terrain, UInt32 x, UInt32 y)
{
	return Terrain->HeightMap[(Terrain->Height * y) + x].Position[1];
}

float TerrainGetHeightAt(struct TerrainType * Terrain, UInt32 x, UInt32 z)
{
	UInt32 LeftX, OutZ;
	float FracX, FracZ, Height[4];

	// Check if input are out of range
	MathCheckBounds((Int32*)&x, 0, (Terrain->Width - 1));
	MathCheckBounds((Int32*)&z, 0, (Terrain->Height - 1));
	
	// Compute the grid cell in which (x, z) lies and how close we are to the left and outward edges
	LeftX = x;

	if (LeftX == Terrain->Width - 1)
		LeftX--;

	FracX = (float)(x - LeftX);
	OutZ = z;

	if (OutZ == Terrain->Width - 1)
	{
		OutZ--;
	}

	FracZ = (float)(z - OutZ);
	
	// Compute the four heights for the grid cell
	Height[0] = TerrainGetHeight(Terrain, LeftX, OutZ);
	Height[1] = TerrainGetHeight(Terrain, LeftX, OutZ + 1);
	Height[2] = TerrainGetHeight(Terrain, LeftX + 1, OutZ);
	Height[3] = TerrainGetHeight(Terrain, LeftX + 1, OutZ + 1);
	
	// Take a weighted average of the four heights
	return (1 - FracX) * ((1 - FracZ) * Height[0] + FracZ * Height[1]) +
		FracX * ((1 - FracZ) * Height[2] + FracZ * Height[3]);
}

void TerrainUpdateCameraAngle(struct TerrainType * Terrain, struct Event * Evt, float Degrees)
{
	static vec2_t MousePosition = {{0}};
	static bool AngleUpdate = false;

	if (Evt->Type == MouseButtonPressed)
	{
		if (Evt->MouseButton.Button == RightButton)
			AngleUpdate = true;
	}

	if (Evt->Type == MouseButtonReleased)
	{
		if (Evt->MouseButton.Button == RightButton)
			AngleUpdate = false;
	}

	if (AngleUpdate)
	{
		if (Evt->Type == MouseMoved)
		{
			CameraChangeHeading(TerrainCamera, -(MousePosition[0] - Evt->MouseMove.X));
			CameraChangePitch(TerrainCamera, -(MousePosition[1] - Evt->MouseMove.Y));
		}

		// Format string
		#ifdef DEBUG
		sprintf(CameraText, "Camera position (%.4f, %.4f, %.4f - Angle: %.4f)",
				-TerrainCamera->Position[0], -TerrainCamera->Position[1], -TerrainCamera->Position[2],
				TerrainCamera->HeadingDegrees);
		#endif
	}

	if (Evt->Type == MouseMoved)
	{
		MousePosition[0] = (float)Evt->MouseMove.X;
		MousePosition[1] = (float)Evt->MouseMove.Y;
	}
}

void TerrainUpdateMovement(struct TerrainType * Terrain, struct Event * Evt, float Distance)
{
	bool PositionUpdated = false;

	//TerrainCamera->ForwardVelocity = 0.0f;
	//Vector3fSet(&TerrainCamera->Direction, 1.0f, 1.0f, 1.0f);

	if (WindowIsKeyPressed(W))
	{
		//float DistX = Distance * cos(degtorad(TerrainCamera->HeadingDegrees + 90.0f));
		//float DistY = Distance * sin(degtorad(TerrainCamera->HeadingDegrees + 90.0f));

		//Vector3fIncrement(&UserPos, DistX, 0.0f, DistY);
		//CameraChangePosition(TerrainCamera, UserPos[0] - 10.0f, 0.0f, UserPos[1] - 10.0f);

		TerrainCamera->Direction[0] = 2.0f;
		PositionUpdated = true;
	}

	if (WindowIsKeyPressed(S))
	{
		//float DistX = -Distance * cos(degtorad(TerrainCamera->HeadingDegrees + 90.0f));
		//float DistY = -Distance * sin(degtorad(TerrainCamera->HeadingDegrees + 90.0f));
		
		//Vector3fIncrement(&UserPos, DistX, 0.0f, DistY);
		//CameraChangePosition(TerrainCamera, UserPos[0] - 10.0f, 0.0f, UserPos[1] - 10.0f);
		TerrainCamera->Direction[0] = -2.0f;
		PositionUpdated = true;
	}

	if (WindowIsKeyPressed(D))
	{
		//float DistX = -Distance * cos(degtorad(TerrainCamera->HeadingDegrees));
		//float DistY = -Distance * sin(degtorad(TerrainCamera->HeadingDegrees));

		//Vector3fIncrement(&UserPos, DistX, 0.0f, DistY);
		//CameraChangePosition(TerrainCamera, UserPos[0] - 10.0f, 0.0f, UserPos[1] - 10.0f);
		TerrainCamera->Direction[2] = 2.0f;
		PositionUpdated = true;
	}

	if (WindowIsKeyPressed(A))
	{
		//float DistX = Distance * cos(degtorad(TerrainCamera->HeadingDegrees));
		//float DistY = Distance * sin(degtorad(TerrainCamera->HeadingDegrees));

		//Vector3fIncrement(&UserPos, DistX, 0.0f, DistY);
		//CameraChangePosition(TerrainCamera, UserPos[0] - 10.0f, 0.0f, UserPos[1] - 10.0f);
		TerrainCamera->Direction[2] = -2.0f;
		PositionUpdated = true;
	}

	if (PositionUpdated)
	{
		/*float Height = TerrainGetHeightAt(Terrain, abs((UInt32)UserPos[0]), abs((UInt32)UserPos[2]));
		//TerrainCamera->Position[1] = -10.0f - Height;
		UserPos[1] = Height;

		// Format string
		#ifdef DEBUG
		sprintf(CameraText, "Camera position (%.4f, %.4f, %.4f - Angle: %.4f)",
				-TerrainCamera->Position[0], -TerrainCamera->Position[1], -TerrainCamera->Position[2],
				TerrainCamera->HeadingDegrees);
		#endif

		TerrainCamera->ForwardVelocity = 50.0f;*/
	}
}

void TerrainRenderSection(struct TerrainType * Terrain, struct BoundingQuad * Quad)
{
	// x0 && y0 > 0
	// x1 < Terrain->Width - 1 && y1 < Terrain->Height - 1
	UInt32 i, j, k, Index;
	GLfloat Vector[3] = { 0.0f, 0.0f, 0.0f };

	for (j = (UInt32)Quad->Bounds[0][1]; j < (UInt32)Quad->Bounds[1][1]; j++)
	{
	 	for (i = (UInt32)Quad->Bounds[0][0]; i < (UInt32)Quad->Bounds[1][0]; i++)
		{
			Index = (((Terrain->Height - 1) * j) + i) * 6;

			for (k = 0; k < 6; k++)
			{
				//if (FrustumCheckPoint(&TerrainCamera->Frustum, &Terrain->Vertices[Index].Position))
				//{
					float VertexColor = 1.25f - (Terrain->Vertices[Index].Position[1] / 10.0f);

					// Color
					glColor3f(VertexColor, VertexColor, VertexColor);

					Vector3fToGlArray(&Terrain->Vertices[Index].Normal, Vector);
					glNormal3fv(Vector);

					Vector3fToGlArray(&Terrain->Vertices[Index].Position, Vector);
					glVertex3fv(Vector);
				//}

				Index++;
			}
		}
	}
}

void TerrainRenderTest(struct TerrainType * Terrain)
{
	struct BoundingQuad Quad;
	
	// Set the view matrix
	CameraSetPrespective(TerrainCamera);

	// Construct the frustum
	FrustumUpdateFaster(&TerrainCamera->Frustum, GL_HELPER_SCREEN_DEPTH);

	// Get the camera view aera (only x and z axis)
	FrustumGetViewArea(&TerrainCamera->Frustum, &Quad);

	// Check if input are out of range
	MathCheckBoundsf(&Quad.Bounds[0][0], 0.0f, (float)(Terrain->Width - 1));
	MathCheckBoundsf(&Quad.Bounds[1][0], 0.0f, (float)(Terrain->Width - 1));
	MathCheckBoundsf(&Quad.Bounds[0][1], 0.0f, (float)(Terrain->Height - 1));
	MathCheckBoundsf(&Quad.Bounds[1][1], 0.0f, (float)(Terrain->Height - 1));

	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, (GLfloat*)&TerrainAmbientLight);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, (GLfloat*)&TerrainLightColor);
	glLightfv(GL_LIGHT0, GL_POSITION, (GLfloat*)&TerrainLightPos);

	glBegin(GL_TRIANGLES);

	TerrainRenderSection(Terrain, &Quad);

	glEnd();
}