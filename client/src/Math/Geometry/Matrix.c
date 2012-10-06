////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Matrix.h>

void Matrix4fIdentity(struct Matrix4f * Matrix)
{
    Matrix->m[0][0] = 1.0f, Matrix->m[0][1] = 0.0f, Matrix->m[0][2] = 0.0f, Matrix->m[0][3] = 0.0f;
    Matrix->m[1][0] = 0.0f, Matrix->m[1][1] = 1.0f, Matrix->m[1][2] = 0.0f, Matrix->m[1][3] = 0.0f;
    Matrix->m[2][0] = 0.0f, Matrix->m[2][1] = 0.0f, Matrix->m[2][2] = 1.0f, Matrix->m[2][3] = 0.0f;
    Matrix->m[3][0] = 0.0f, Matrix->m[3][1] = 0.0f, Matrix->m[3][2] = 0.0f, Matrix->m[3][3] = 1.0f;
}

void Matrix4fCopy(struct Matrix4f * Dest, struct Matrix4f * Source)
{
	if (Source && Dest)
	{
		Dest->m[0][0] = Source->m[0][0];
		Dest->m[0][1] = Source->m[0][1];
		Dest->m[0][2] = Source->m[0][2];
		Dest->m[0][3] = Source->m[0][3];

		Dest->m[1][0] = Source->m[1][0];
		Dest->m[1][1] = Source->m[1][1];
		Dest->m[1][2] = Source->m[1][2];
		Dest->m[1][3] = Source->m[1][3];

		Dest->m[2][0] = Source->m[2][0];
		Dest->m[2][1] = Source->m[2][1];
		Dest->m[2][2] = Source->m[2][2];
		Dest->m[2][3] = Source->m[2][3];

		Dest->m[3][0] = Source->m[3][0];
		Dest->m[3][1] = Source->m[3][1];
		Dest->m[3][2] = Source->m[3][2];
		Dest->m[3][3] = Source->m[3][3];
	}
}

float Matrix3fDeterminant(struct Matrix3f * Matrix)
{
	return (Matrix->m[0][0] * Matrix->m[1][1] * Matrix->m[2][2]) +
		   (Matrix->m[1][0] * Matrix->m[2][1] * Matrix->m[0][2]) +
		   (Matrix->m[0][1] * Matrix->m[1][2] * Matrix->m[2][0]) -
		   (Matrix->m[2][0] * Matrix->m[1][1] * Matrix->m[0][2]) -
		   (Matrix->m[1][0] * Matrix->m[0][1] * Matrix->m[2][2]) -
		   (Matrix->m[2][1] * Matrix->m[1][2] * Matrix->m[0][0]);
};

void Matrix4fMultiply(struct Matrix4f * Matrix, struct Matrix4f * A, struct Matrix4f * B)
{
	uint32 i, j, k;

	for (i = 0; i < 4; i++)
	{
		for (j = 0; j < 4; j++)
		{
			for (k = 0, Matrix->m[i][j] = 0; k < 4; k++)
			{
				Matrix->m[i][j] += A->m[i][k] * B->m[k][j];
			}
		}
	}
}

void Matrix4fVertor3fMultiply(struct Vector3f * VertOut, struct Matrix4f * Matrix, struct Vector3f * Vert)
{
	VertOut->x = Vert->x * Matrix->m[0][0] + Vert->y * Matrix->m[0][1] + Vert->z * Matrix->m[0][2] + Matrix->m[0][3];
	VertOut->y = Vert->x * Matrix->m[1][0] + Vert->y * Matrix->m[1][1] + Vert->z * Matrix->m[1][2] + Matrix->m[1][3];
	VertOut->z = Vert->x * Matrix->m[2][0] + Vert->y * Matrix->m[2][1] + Vert->z * Matrix->m[2][2] + Matrix->m[2][3];
}

void Matrix4fToGlMatrix(struct Matrix4f * Matrix, GLfloat * GLMatrix)
{
	uint32 i, j, k;

	for (i = 0, k = 0; i < 4; i++)
	{
		for (j = 0; j < 4; j++)
		{
			GLMatrix[k] = Matrix->m[i][j];
			k++;
		}
	}
}

void Matrix4fFromGlMatrix(struct Matrix4f * Matrix, GLfloat * GLMatrix)
{
	uint32 i, j, k;

	for (i = 0, k = 0; i < 4; i++)
	{
		for (j = 0; j < 4; j++)
		{
			Matrix->m[i][j] = GLMatrix[k];
			k++;
		}
	}
}