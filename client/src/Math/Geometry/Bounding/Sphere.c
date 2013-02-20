////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Bounding/Sphere.h>
#include <Math/Geometry/Bounding/Box.h>
#include <Math/General.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
/// Create a bounding sphere
////////////////////////////////////////////////////////////
struct BoundingSphere * BoundingSphereCreate()
{
	struct BoundingSphere * SpherePtr = (struct BoundingSphere*)Allocate(sizeof(struct BoundingSphere));

	if (SpherePtr)
	{
		BoundingSphereSetNull(SpherePtr);

		return SpherePtr;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy a bounding sphere
////////////////////////////////////////////////////////////
void BoundingSphereDestroy(struct BoundingSphere * Sphere)
{
	Deallocate(Sphere);
}

////////////////////////////////////////////////////////////
/// Copy a bounding sphere
////////////////////////////////////////////////////////////
void BoundingSphereCopy(struct BoundingSphere * Dest, struct BoundingSphere * Source)
{
	if (Dest && Source)
	{
		Vector3fCopy(&Dest->Center, &Source->Center);
		Dest->Radius = Source->Radius;
	}
}

////////////////////////////////////////////////////////////
/// Set to null a bounding sphere
////////////////////////////////////////////////////////////
void BoundingSphereSetNull(struct BoundingSphere * Sphere)
{
	if (Sphere)
	{
		Sphere->Radius = 0.0f;
		Vector3fSetNull(&Sphere->Center);
	}
}

////////////////////////////////////////////////////////////
/// Check if two bounding box are colliding
////////////////////////////////////////////////////////////
bool BoundingSphereCollision(struct BoundingSphere * Sphere, struct BoundingSphere * Other)
{
	struct Vector3f CenterDistance;
	float SquaredDistance;

	Vector3fSubtractEx(&CenterDistance, &Other->Center, &Sphere->Center);

	SquaredDistance = Vector3fLengthSquared(&CenterDistance);

	if (SquaredDistance <= (Sphere->Radius + Other->Radius) * (Sphere->Radius + Other->Radius))
		return true;

	return false;
}

////////////////////////////////////////////////////////////
/// Check if a bounding sphere is colliding with a box
////////////////////////////////////////////////////////////
uint32 BoundingSphereCollisionBox(struct BoundingSphere * Sphere, struct BoundingBox * Box)
{
	return BoundingBoxCollisionSphere(Box, &Sphere->Center, Sphere->Radius);
}

////////////////////////////////////////////////////////////
/// Check if a bounding sphere is colliding with a point
////////////////////////////////////////////////////////////
bool BoundingSphereCollisionPoint(struct BoundingSphere * Sphere, struct Vector3f * Point)
{
	struct Vector3f CenterDistance;
	float SquaredDistance;

	Vector3fSubtractEx(&CenterDistance, Point, &Sphere->Center);

	SquaredDistance = Vector3fLengthSquared(&CenterDistance);

	if (SquaredDistance <= Sphere->Radius * Sphere->Radius)
		return true;

	return false;
}

////////////////////////////////////////////////////////////
/// Check if a bounding sphere is colliding with a polygon
////////////////////////////////////////////////////////////
bool BoundingSphereCollisionPolygon(struct BoundingSphere * Sphere, struct Plane * PlaneEquation, struct Vector3f * Vertices, uint32 Count)
{
	// ..

	return false;
}