#ifndef	MATH_GEOMETRY_MATRIX_H
#define MATH_GEOMETRY_MATRIX_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Config.h>
#include <Math/Geometry/Vector.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct Matrix3f
{
	float m[3][3];
};

struct Matrix4f
{
	float m[4][4];
};

float Matrix3fDeterminant(struct Matrix3f * Matrix);

void Matrix4fIdentity(struct Matrix4f * Matrix);
void Matrix4fCopy(struct Matrix4f * Dest, struct Matrix4f * Source);
void Matrix4fMultiply(struct Matrix4f * Matrix, struct Matrix4f * A, struct Matrix4f * B);
void Matrix4fVertor3fMultiply(struct Vector3f * VertOut, struct Matrix4f * Matrix, struct Vector3f * Vert);
void Matrix4fToGlMatrix(struct Matrix4f * Matrix, GLfloat * GLMatrix);
void Matrix4fFromGlMatrix(struct Matrix4f * Matrix, GLfloat * GLMatrix);

#endif // MATH_GEOMETRY_MATRIX_H