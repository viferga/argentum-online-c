#ifndef	MATH_GEOMETRY_QUATERNION_H
#define MATH_GEOMETRY_QUATERNION_H

////////////////////////////////////////////////////////////
/// References:
///  [1] GPWiki - OpenGL Tutorials: Using Quaternions 
///  [2] A.J.'s Computer Science Page
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Vector.h>
#include <Math/Geometry/Matrix.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct Quaternion 
{
	float w, x, y, z;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////
void  QuaterionSet(struct Quaternion * Quat, float x, float y, float z, float w);
void  QuaternionCopy(struct Quaternion * Dest, struct Quaternion * Source);
void  QuaternionIdentity(struct Quaternion * Quat);
void  QuaternionConjugate(struct Quaternion * Src, struct Quaternion * Dest);
void  QuaternionInverse(struct Quaternion * Quat);
float QuaternionDotProduct(struct Quaternion * Q1, struct Quaternion * Q2);
float QuaternionMagnitude(struct Quaternion * Quat);
void  QuaternionComputeW(struct Quaternion * Quat);
void  QuaternionNormalize(struct Quaternion * Quat);
void  QuaternionMultQuaternion(struct Quaternion * Q1, struct Quaternion * Q2, struct Quaternion * Result);
void QuaternionMultQuaternionEx(struct Quaternion * Q1, struct Quaternion * Q2, struct Quaternion * Result);
void  QuaternionMultVector3f(struct Quaternion * Quat, struct Vector3f * Vec, struct Quaternion * Result);
void  QuaternionRotatePoint(struct Quaternion * Quat, struct Vector3f * Src, struct Vector3f * Dest);
void  QuaternionSlerp(struct Quaternion * Q1, struct Quaternion * Q2, float t, struct Quaternion * Result);
void  QuaternionToMatrix(struct Quaternion * Quat, struct Matrix4f * Matrix);
void  QuaternionFromMatrix(struct Quaternion * Quat, struct Matrix4f * Matrix);
void  QuaternionToAxisAngle(struct Quaternion * Quat, struct Vector3f * Axis, float * Angle);
void  QuaternionFromAxisAngle(struct Quaternion * Quat, struct Vector3f * Axis, float Angle);
void  QuaternionFromEuler(struct Quaternion * Quat, float Pitch, float Yaw, float Roll);
void  QuaternionFromEulerEx(struct Quaternion * Quat, struct Matrix4f * Matrix, struct Vector3f * EulerRotation, bool Constrained);

#endif // MATH_GEOMETRY_QUATERNION_H
