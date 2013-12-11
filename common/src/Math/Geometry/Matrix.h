#ifndef	MATH_GEOMETRY_MATRIX_H
#define MATH_GEOMETRY_MATRIX_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Vector.h>
#include <Math/Geometry/Quaternion.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define MATRIX_AXIS_X	0x00
#define MATRIX_AXIS_Y	0x01
#define MATRIX_AXIS_Z	0x02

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

void Matrix4fRotateAngle(struct Matrix4f * Matrix, float Angle, uint32 Axis);

void Matrix4fRotateVector(struct Matrix4f * Matrix, struct Vector3f * Vector);

void Matrix4fRotateQuaternion(struct Matrix4f * Matrix, struct Quaternion * Quat);

void Matrix4fScale(struct Matrix4f * Matrix, float x, float y, float z);

void Matrix4fScaleVector(struct Matrix4f * Matrix, struct Vector3f * Vector);

struct Matrix4f * Matrix4fTranslate(struct Matrix4f * Matrix, float x, float y, float z);

void Matrix4fTransform(struct Matrix4f * Matrix, float x, float y, float z);

void Matrix4fTransformVector(struct Matrix4f * Matrix, struct Vector3f * Vector);

struct Matrix4f * Matrix4fLoadOrtho(struct Matrix4f * Matrix, float Left, float Right, float Bottom, float Top, float Near, float Far);

struct Matrix4f * Matrix4fLoadView(struct Matrix4f * Matrix, struct Vector3f * Front, struct Vector3f * Up, struct Vector3f * Side);

#endif // MATH_GEOMETRY_MATRIX_H
