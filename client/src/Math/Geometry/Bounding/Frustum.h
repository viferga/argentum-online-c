#ifndef MATH_GEOMETRY_BOUNDINGVOLUME_FRUSTUM_H
#define MATH_GEOMETRY_BOUNDINGVOLUME_FRUSTUM_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Plane.h>
#include <Math/Geometry/Matrix.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define FRUSTUM_TOP				0x00
#define FRUSTUM_BOTTOM			0x01
#define FRUSTUM_RIGHT			0x02
#define FRUSTUM_LEFT			0x03
#define FRUSTUM_NEAR			0x04
#define FRUSTUM_FAR				0x05

#define FRUSTUM_PLANES_SIZE		0x06

#define FRUSTUM_OUTSIDE			0x00
#define FRUSTUM_INSIDE			0x01
#define FRUSTUM_OVERLAP			0x02

#define FRUSTUM_OVERLAP_TOP		0x02
#define FRUSTUM_OVERLAP_BOTTOM	0x04
#define FRUSTUM_OVERLAP_RIGHT	0x08
#define FRUSTUM_OVERLAP_LEFT	0x10
#define FRUSTUM_OVERLAP_NEAR	0x20
#define FRUSTUM_OVERLAP_FAR		0x40



////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct FrustumType
{
	struct PlaneType Planes[FRUSTUM_PLANES_SIZE];
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Checks if a point is in the viewing volume
////////////////////////////////////////////////////////////
bool FrustumCheckPoint(struct FrustumType * Frustum, struct Vector3f * Point);

////////////////////////////////////////////////////////////
/// Checks if a sphere is in the viewing volume
////////////////////////////////////////////////////////////
bool FrustumCheckSphere(struct FrustumType * Frustum, struct Vector3f * Position, float Radius);

////////////////////////////////////////////////////////////
/// Checks if a sphere is in the viewing volume (indicating where is it)
////////////////////////////////////////////////////////////
uint32 FrustumCheckSpherePosition(struct FrustumType * Frustum, struct Vector3f * Position, float Radius);

////////////////////////////////////////////////////////////
/// Checks if a sphere is in the viewing volume, return
/// the distance to the frustum on success
////////////////////////////////////////////////////////////
float FrustumCheckSphereDistance(struct FrustumType * Frustum, struct Vector3f * Position, float Radius);

bool FrustumCheckCube(struct FrustumType * Frustum, struct Vector3f * Position, float Radius);

uint32 FrustumCheckCubePosition(struct FrustumType * Frustum, struct Vector3f * Position, float Radius);

bool FrustumCheckRectangle(struct FrustumType * Frustum, struct Vector3f * Position, struct Vector3f * Size);

bool FrustumCheckPolygon(struct FrustumType * Frustum, struct Vector3f * Points, uint32 PointSize);

////////////////////////////////////////////////////////////
/// Check if a bounding box is colliding with a view frustum volume
///
///     plane    index     clip flag
///     -----    -----     ---------
///    (completely inside    0x00)
///    (completely outside   0x01)
///     top        0         0x02
///     bottom     1         0x04
///     right      2         0x08
///     left       3         0x10
///     near       4         0x20
///     far        5         0x40
////////////////////////////////////////////////////////////
uint32 FrustumCheckBoundingBox(struct FrustumType * Frustum, struct BoundingBox * Box, uint32 ClipFlags);

void FrustumUpdate(struct FrustumType * Frustum, struct Matrix4f * ViewProj, float Depth);

void FrustumUpdateEx(struct FrustumType * Frustum, struct Matrix4f * View,
					 struct Matrix4f * Proj, struct Matrix4f * ViewProj, float Depth);

void FrustumRender(struct FrustumType * Frustum);

#endif // MATH_GEOMETRY_BOUNDINGVOLUME_FRUSTUM_H
