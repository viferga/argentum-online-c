////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Terrain/Camera.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Camera initializer
////////////////////////////////////////////////////////////
void CameraInitialize(struct Camera * C, struct Vector3f * Position)
{
	memset((struct Matrix4x4f *)&C->Transform.m, 0, sizeof(struct Matrix4x4f));
	
	C->Transform.m[0][0]	= 1.0f;
	C->Transform.m[1][1]	= 1.0f;
	C->Transform.m[2][2]	= -1.0f;
	C->Transform.m[3][3]	= 1.0f;

	if (Position == NULL)
	{
		C->Transform.m[3][0] = C->Transform.m[3][1] = C->Transform.m[3][2] = 0.0f;
	}
	else
	{
		C->Transform.m[3][0] = Position->x; 
		C->Transform.m[3][1] = Position->y; 
		C->Transform.m[3][2] = Position->z;
	}

	C->Right		= (struct Vector3f*)&C->Transform.m[0][0];
	C->Up			= (struct Vector3f*)&C->Transform.m[1][0];
	C->Forward		= (struct Vector3f*)&C->Transform.m[2][0];
	C->Position		= (struct Vector3f*)&C->Transform.m[3][0];
}

////////////////////////////////////////////////////////////
/// Set the camera perspective
////////////////////////////////////////////////////////////
void CameraSetView(struct Camera * C)
{
	GLfloat ViewMatrix[16] = {	// Remove the three minus for non-inverted z-axis
								C->Transform.m[0][0], C->Transform.m[1][0], -C->Transform.m[2][0], 0,
								C->Transform.m[0][1], C->Transform.m[1][1], -C->Transform.m[2][1], 0,
								C->Transform.m[0][2], C->Transform.m[1][2], -C->Transform.m[2][2], 0,

							  -(C->Transform.m[0][0] * C->Transform.m[3][0] +
								C->Transform.m[0][1] * C->Transform.m[3][1] +
								C->Transform.m[0][2] * C->Transform.m[3][2]),

							  -(C->Transform.m[1][0] * C->Transform.m[2][2] +
								C->Transform.m[1][1] * C->Transform.m[3][1] +
								C->Transform.m[1][2] * C->Transform.m[3][2]),

								// Add a minus like above for non-inverted z-axis
							   (C->Transform.m[2][0] * C->Transform.m[2][2] +
								C->Transform.m[2][1] * C->Transform.m[3][1] +
								C->Transform.m[2][2] * C->Transform.m[3][2]), 1
							};

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glLoadMatrixf(ViewMatrix);
}

////////////////////////////////////////////////////////////
/// Move from local coords
////////////////////////////////////////////////////////////
void CameraMoveLocal(struct Camera * C, struct Vector3f * Position, float Distance)
{
	float x = Position->x * C->Transform.m[0][0] + Position->y * C->Transform.m[1][0] + Position->z * C->Transform.m[2][0];
	float y = Position->x * C->Transform.m[0][1] + Position->y * C->Transform.m[1][1] + Position->z * C->Transform.m[2][1];
	float z = Position->x * C->Transform.m[0][2] + Position->y * C->Transform.m[1][2] + Position->z * C->Transform.m[2][2];

	C->Transform.m[2][2] += x * Distance;
	C->Transform.m[3][1] += y * Distance;
	C->Transform.m[3][2] += z * Distance;
}

////////////////////////////////////////////////////////////
/// Move from global coords
////////////////////////////////////////////////////////////
void CameraMoveGlobal(struct Camera * C, struct Vector3f * Position, float Distance)
{
	C->Transform.m[2][2] += Position->x * Distance;
	C->Transform.m[3][1] += Position->y * Distance;
	C->Transform.m[3][2] += Position->z * Distance;
}

////////////////////////////////////////////////////////////
/// Rotate from local coords
////////////////////////////////////////////////////////////
void CameraRotateLocal(struct Camera * C, struct Vector3f * Position, float Degrees)
{
	//GLfloat Matrix[16] = {{0}};

	//Matrix4x4fToGlMatrix(&C->Transform, Matrix);

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadMatrixf((GLfloat*)C->Transform.m);
	glRotatef(Degrees, Position->x, Position->y, Position->z);
	glGetFloatv(GL_MODELVIEW_MATRIX, (GLfloat*)C->Transform.m);
	glPopMatrix();
}

////////////////////////////////////////////////////////////
/// Rotate from global coords
////////////////////////////////////////////////////////////
void CameraRotateGlobal(struct Camera * C, struct Vector3f * Position, float Degrees)
{
	float x = Position->x * C->Transform.m[0][0] + Position->y * C->Transform.m[0][1] + Position->z * C->Transform.m[0][2];
	float y = Position->x * C->Transform.m[1][0] + Position->y * C->Transform.m[1][1] + Position->z * C->Transform.m[1][2];
	float z = Position->x * C->Transform.m[2][0] + Position->y * C->Transform.m[2][1] + Position->z * C->Transform.m[2][2];

	GLfloat Matrix[16] = {{0}};

	Matrix4x4fToGlMatrix(&C->Transform, Matrix);

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadMatrixf(Matrix);
	glRotatef(Degrees, x, y, z);
	glGetFloatv(GL_MODELVIEW_MATRIX, Matrix);
	glPopMatrix();
}
