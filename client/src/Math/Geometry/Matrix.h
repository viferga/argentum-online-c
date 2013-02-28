#ifndef	MATH_GEOMETRY_MATRIX_H
#define MATH_GEOMETRY_MATRIX_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Vector.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct Matrix3f
{
	union
	{
		float m[3][3];
		float v[9];
	};
};

struct Matrix4f
{
	union
	{
		float m[4][4];
		float v[16];
	};
};

void Matrix4fIdentity(struct Matrix4f * Matrix);
void Matrix4fCopy(struct Matrix4f * Dest, struct Matrix4f * Source);
void Matrix4fMultiply(struct Matrix4f * Matrix, struct Matrix4f * A, struct Matrix4f * B);
void Matrix4fVertor3fMultiply(struct Vector3f * VertOut, struct Matrix4f * Matrix, struct Vector3f * Vert);
float Matrix3fDeterminant(struct Matrix3f * Matrix);

#endif // MATH_GEOMETRY_MATRIX_H