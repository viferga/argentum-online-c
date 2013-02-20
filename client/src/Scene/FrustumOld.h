#ifndef TERRAIN_FRUSTUM_H
#define TERRAIN_FRUSTUM_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Config.h>
#include <Math/Geometry/Matrix.h>
#include <Math/Geometry/Plane.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define FRUSTUM_NEAR		0x00
#define FRUSTUM_FAR			0x01
#define FRUSTUM_LEFT		0x02
#define FRUSTUM_RIGHT		0x03
#define FRUSTUM_TOP			0x04
#define FRUSTUM_BOTTOM		0x05
#define FRUSTUM_PLANES_SIZE	0x06

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct FrustumType
{
	struct Plane Planes[FRUSTUM_PLANES_SIZE];
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

void FrustumConstruct(struct FrustumType * Frustum, float ScreenDepth, struct Matrix4x4f * Projection, struct Matrix4x4f * View);
bool FrustumCheckPoint(struct FrustumType * Frustum, float X, float Y, float Z);
bool FrustumCheckCube(struct FrustumType * Frustum, float CenterX, float CenterY, float CenterZ, float Radius);
bool FrustumCheckSphere(struct FrustumType * Frustum, float CenterX, float CenterY, float CenterZ, float Radius);
bool FrustumCheckRectangle(struct FrustumType * Frustum, float CenterX, float CenterY, float CenterZ, float SizeX, float SizeY, float SizeZ);

#endif // TERRAIN_FRUSTUM_H