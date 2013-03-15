#ifndef	MATH_GEOMETRY_VECTOR_H
#define MATH_GEOMETRY_VECTOR_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/General.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define VECTOR_COORD_X		0x00
#define VECTOR_COORD_Y		0x01
#define VECTOR_COORD_Z		0x02

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct Vector2f
{
	union
	{
		struct
		{
			float x, y;
		};
		float v[2];
	};
};

struct Vector3f
{
	union
	{
		struct
		{
			float x, y, z;
		};
		float v[3];
	};
};

struct Vector4f
{
	union
	{
		struct
		{
			float x, y, z, w;
		};
		float v[4];
	};
};

static struct Vector3f Vector3fAxisX = { 1.0f, 0.0f, 0.0f };
static struct Vector3f Vector3fAxisY = { 0.0f, 1.0f, 0.0f };
static struct Vector3f Vector3fAxisZ = { 0.0f, 0.0f, 1.0f };
static struct Vector3f Vector3fNull	 = { 0.0f, 0.0f, 0.0f };

void Vector2fCopy(struct Vector2f * Dest, struct Vector2f * Src);

void Vector2fSet(struct Vector2f * Vector, float x, float y);

void Vector2fSetNull(struct Vector2f * Vector);

void Vector3fCopy(struct Vector3f * Dest, struct Vector3f * Src);

void Vector3fSetNull(struct Vector3f * Vector);

void Vector3fSet(struct Vector3f * Vector, float x, float y, float z);

struct Vector3f * Vector3fGet(float x, float y, float z);

void Vector3fAdd(struct Vector3f * Dest, struct Vector3f * Src);

void Vector3fSubtract(struct Vector3f * Dest, struct Vector3f * Src);

void Vector3fSubtractEx(struct Vector3f * Dest, struct Vector3f * Left, struct Vector3f * Right);

void Vector3fIncrement(struct Vector3f * Vector, float x, float y, float z);

void Vector3fDecrement(struct Vector3f * Vector, float x, float y, float z);

void Vector3fMultiply(struct Vector3f * Vector, float Scale);

void Vector3fMultiplyEx(struct Vector3f * Dest, struct Vector3f * Source, float Scale);

void Vector3fDivide(struct Vector3f * Vector, float Scale);

void Vector3fOpposite(struct Vector3f * Dest, struct Vector3f * Src);

float Vector3fLength(struct Vector3f * Vector);

float Vector3fLengthSquared(struct Vector3f * Vector);

void Vector3fNormalize(struct Vector3f * Vector);

void Vector3fRotate(struct Vector3f * Vector, float Degres, uint32 Coord);

float Vector3fDot(struct Vector3f * v1, struct Vector3f * v2);

void Vector3fCross(struct Vector3f * v1, struct Vector3f * v2, struct Vector3f * Result);

void Vector3fToArray(struct Vector3f * Vector, float * Array);

float Vector3fDistance(struct Vector3f * v1, struct Vector3f * v2);

void Vector3fGetDimensions(struct Vector3f * Vertices, float VertsSize, struct Vector3f * Center, float * Size);

void Vector3fLerp(struct Vector3f * Dest, struct Vector3f * Src, float Factor);

void Vector3fLerpEx(struct Vector3f * Left, struct Vector3f * Right, float Factor, struct Vector3f * Dest);

#endif // MATH_GEOMETRY_VECTOR_H
