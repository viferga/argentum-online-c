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

void Matrix4fRotateAngle(struct Matrix4f * Matrix, float Angle, uint32 Axis)
{
	float AngleCos = (float)cos(Angle);
	float AngleSin = (float)sin(Angle);

	Matrix4fIdentity(Matrix);

	switch (Axis)
	{
		case MATRIX_AXIS_X :
		{
			Matrix->m[1][1] = Matrix->m[2][2] = AngleCos;
			Matrix->m[2][1] = -AngleSin;
			Matrix->m[1][2] = AngleSin;
			break;
		}

		case MATRIX_AXIS_Y :
		{
			Matrix->m[0][0] = Matrix->m[2][2] = AngleCos;
			Matrix->m[0][2] = -AngleSin;
			Matrix->m[2][0] = AngleSin;
			break;
		}

		case MATRIX_AXIS_Z :
		{
			Matrix->m[0][0] = Matrix->m[1][1] = AngleCos;
			Matrix->m[1][0] = -AngleSin;
			Matrix->m[0][1] = AngleSin;
			break;
		}

		default :
			break;
	}
}


void Matrix4fRotateVector(struct Matrix4f * Matrix, struct Vector3f * Vector)
{
	Matrix4fIdentity(Matrix);

	if (Vector->x != 0.0f)
	{
		float AngleCos = (float)cos(Vector->x);
		float AngleSin = (float)sin(Vector->x);

		Matrix->m[1][1] = Matrix->m[2][2] = AngleCos;
		Matrix->m[2][1] = -AngleSin;
		Matrix->m[1][2] = AngleSin;
	}

	if (Vector->y != 0.0f)
	{
		float AngleCos = (float)cos(Vector->y);
		float AngleSin = (float)sin(Vector->y);

		Matrix->m[0][0] = Matrix->m[2][2] = AngleCos;
		Matrix->m[0][2] = -AngleSin;
		Matrix->m[2][0] = AngleSin;
	}

	if (Vector->z != 0.0f)
	{
		float AngleCos = (float)cos(Vector->z);
		float AngleSin = (float)sin(Vector->z);

		Matrix->m[0][0] = Matrix->m[1][1] = AngleCos;
		Matrix->m[1][0] = -AngleSin;
		Matrix->m[0][1] = AngleSin;
	}
}

void Matrix4fRotateQuaternion(struct Matrix4f * Matrix, struct Quaternion * Quat)
{
	float xy = Quat->x * Quat->y;  float xz = Quat->x * Quat->z;  float xw = Quat->x * Quat->w;
	float yz = Quat->y * Quat->z;  float yw = Quat->y * Quat->w;
	float zw = Quat->z * Quat->w;

	Matrix->m[3][3] = 1.0f;

	Matrix->m[0][0] = (1-(2*( (Quat->y * Quat->y) + (Quat->z * Quat->z))));
	Matrix->m[1][0] = 2*(xy-zw);
	Matrix->m[2][0] = 2*(yw+xz);

	Matrix->m[0][1] = 2*(xz+zw);
	Matrix->m[1][1] = (1-(2*( (Quat->x * Quat->x) + (Quat->z * Quat->z))));
	Matrix->m[2][1] = 2*(yz-xw);
	
	Matrix->m[0][2] = 2*(xz-yw);
	Matrix->m[1][2] = 2*(yz+xw);
	Matrix->m[2][2] = (1-(2*( (Quat->x * Quat->x) + (Quat->y * Quat->y))));
}

void Matrix4fScale(struct Matrix4f * Matrix, float x, float y, float z)
{
	Matrix4fIdentity(Matrix);

	Matrix->m[0][0] = x;
	Matrix->m[1][1] = y;
	Matrix->m[2][2] = z;
}

void Matrix4fScaleVector(struct Matrix4f * Matrix, struct Vector3f * Vector)
{
	Matrix4fIdentity(Matrix);

	Matrix->m[0][0] = Vector->x;
	Matrix->m[1][1] = Vector->y;
	Matrix->m[2][2] = Vector->z;
}

void Matrix4fTransform(struct Matrix4f * Matrix, float x, float y, float z)
{
	Matrix4fIdentity(Matrix);

	Matrix->m[3][0] = x;
	Matrix->m[3][1] = y;
	Matrix->m[3][2] = z;
}

void Matrix4fTransformVector(struct Matrix4f * Matrix, struct Vector3f * Vector)
{
	Matrix4fIdentity(Matrix);

	Matrix->m[3][0] = Vector->x;
	Matrix->m[3][1] = Vector->y;
	Matrix->m[3][2] = Vector->z;
}
