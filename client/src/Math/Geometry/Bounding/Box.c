////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/General.h>
#include <Math/Geometry/Bounding/Box.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
/// Create a bounding box
////////////////////////////////////////////////////////////
struct BoundingBox * BoundingBoxCreate()
{
	struct BoundingBox * BBoxPtr = (struct BoundingBox*)Allocate(sizeof(struct BoundingBox));

	Vector3fSetNull(&BBoxPtr->Bounds[0]);
	Vector3fSetNull(&BBoxPtr->Bounds[1]);
	Vector3fSetNull(&BBoxPtr->Center);

	return BBoxPtr;
}

////////////////////////////////////////////////////////////
/// Destroy a bounding box
////////////////////////////////////////////////////////////
void BoundingBoxDestroy(struct BoundingBox * Box)
{
	Deallocate(Box);
}

////////////////////////////////////////////////////////////
/// Copy a bounding box
////////////////////////////////////////////////////////////
void BoundingBoxCopy(struct BoundingBox * Dest, struct BoundingBox * Source)
{
	if (Dest && Source)
	{
		BoundingBoxSet(Dest, &Source->Bounds[0], &Source->Bounds[1]);
	}
}

////////////////////////////////////////////////////////////
/// Set to null a bounding box
////////////////////////////////////////////////////////////
void BoundingBoxSetNull(struct BoundingBox * Box)
{
	if (Box)
	{
		BoundingBoxSet(Box, &Vector3fNull, &Vector3fNull);
	}
}

////////////////////////////////////////////////////////////
/// Set the data of a bounding box
////////////////////////////////////////////////////////////
void BoundingBoxSet(struct BoundingBox * Box, struct Vector3f * Min, struct Vector3f * Max)
{
	// Copy the vectors
	Vector3fCopy(&Box->Bounds[0], Min);
	Vector3fCopy(&Box->Bounds[1], Max);

	// Recalculate the center
	BoundingBoxUpdateCenter(Box);
}

////////////////////////////////////////////////////////////
/// Set the data of a bounding box by its center and radius
////////////////////////////////////////////////////////////
void BoundingBoxSetRadius(struct BoundingBox * Box, struct Vector3f * Center, float Radius)
{
	if (Box && Center)
	{
		Vector3fCopy(&Box->Center, Center);
		Vector3fSet(&Box->Bounds[0], Center->x - Radius, Center->y - Radius, Center->z - Radius);
		Vector3fSet(&Box->Bounds[1], Center->x + Radius, Center->y + Radius, Center->z + Radius);
	}
}

////////////////////////////////////////////////////////////
/// Update the center of the bounding box
////////////////////////////////////////////////////////////
void BoundingBoxUpdateCenter(struct BoundingBox * Box)
{
	Vector3fSet(&Box->Center, Box->Bounds[0].x + (Box->Bounds[1].x - Box->Bounds[0].x) * 0.5f,
				 Box->Bounds[0].y + (Box->Bounds[1].y - Box->Bounds[0].y) * 0.5f,
				 Box->Bounds[0].z + (Box->Bounds[1].z - Box->Bounds[0].z) * 0.5f);
}

////////////////////////////////////////////////////////////
/// Create a bounding box from a list of vertices
////////////////////////////////////////////////////////////
void BoundingBoxGenerate(struct BoundingBox * Box, struct Vector3f * VertList, uint32 Size)
{
	uint32 i;

	// Get the minimum and maximum position
	for (i = 0; i < Size; i++)
	{
		// Check the minimum size
		if (Box->Bounds[0].x > VertList[i].x)
			Box->Bounds[0].x = VertList[i].x;

		if (Box->Bounds[0].y > VertList[i].y)
			Box->Bounds[0].y = VertList[i].y;

		if (Box->Bounds[0].z > VertList[i].z)
			Box->Bounds[0].z = VertList[i].z;

		// Check the maximum size
		if (Box->Bounds[1].x < VertList[i].x)
			Box->Bounds[1].x = VertList[i].x;

		if (Box->Bounds[1].y < VertList[i].y)
			Box->Bounds[1].y = VertList[i].y;

		if (Box->Bounds[1].z < VertList[i].z)
			Box->Bounds[1].z = VertList[i].z;

	}

	// Recalculate the center
	BoundingBoxUpdateCenter(Box);
}

////////////////////////////////////////////////////////////
/// Check if two bounding box are colliding
////////////////////////////////////////////////////////////
uint32 BoundingBoxCollision(struct BoundingBox * Box, struct BoundingBox * Other)
{
	// Check if it is outside
	if (Box->Bounds[1].x < Other->Bounds[0].x || Box->Bounds[0].x > Other->Bounds[1].x ||
		Box->Bounds[1].y < Other->Bounds[0].y || Box->Bounds[0].y > Other->Bounds[1].y ||
		Box->Bounds[1].z < Other->Bounds[0].z || Box->Bounds[0].z > Other->Bounds[1].z)
		return BOUNDING_BOX_OUTSIDE;

	// Check if it is inside
	if (Box->Bounds[1].x <= Other->Bounds[1].x && Box->Bounds[0].x >= Other->Bounds[0].x &&
		Box->Bounds[1].y <= Other->Bounds[1].y && Box->Bounds[0].y >= Other->Bounds[0].y &&
		Box->Bounds[1].z <= Other->Bounds[1].z && Box->Bounds[0].z >= Other->Bounds[0].z)
		return BOUNDING_BOX_INSIDE;

	// If it aren't outside and inside, so overlap (collision)
	return BOUNDING_BOX_OVERLAP;
}

////////////////////////////////////////////////////////////
/// Check if a bounding box is colliding with a cube
////////////////////////////////////////////////////////////
uint32 BoundingBoxCollisionCube(struct BoundingBox * Box, struct Vector3f * Center, float Radius)
{
	// Check if it is outside
	if (Box->Bounds[1].x < Center->x - Radius || Box->Bounds[0].x > Center->x + Radius ||
		Box->Bounds[1].y < Center->y - Radius || Box->Bounds[0].y > Center->y + Radius ||
		Box->Bounds[1].z < Center->z - Radius || Box->Bounds[0].z > Center->z + Radius)
		return BOUNDING_BOX_OUTSIDE;

	// Check if it is inside
	if (Box->Bounds[1].x <= Center->x + Radius && Box->Bounds[0].x >= Center->x - Radius &&
		Box->Bounds[1].y <= Center->y + Radius && Box->Bounds[0].y >= Center->y - Radius &&
		Box->Bounds[1].z <= Center->z + Radius && Box->Bounds[0].z >= Center->z - Radius)
		return BOUNDING_BOX_INSIDE;

	// If it aren't outside and inside, so overlap (collision)
	return BOUNDING_BOX_OVERLAP;
}

////////////////////////////////////////////////////////////
/// Check if a bounding box is colliding with a sphere (qri algorithm)
////////////////////////////////////////////////////////////
uint32 BoundingBoxCollisionSphere(struct BoundingBox * Box, struct Vector3f * Sphere, double Radius)
{
	// TODO:
	//	http://www.mrtc.mdh.se/projects/3Dgraphics/paperF.pdf
	return 0;
}

////////////////////////////////////////////////////////////
/// Distance squared to a point from the box (arvos algorithm)
////////////////////////////////////////////////////////////
double BoundingBoxDistanceSquared(struct BoundingBox * Box, struct Vector3f * Point)
{
	//vec3 Distance = { 0.0f, 0.0f, 0.0f };
	// todo

	return 0.0f;
}

////////////////////////////////////////////////////////////
/// Distance to a point from the box
////////////////////////////////////////////////////////////
double BoundingBoxDistance(struct BoundingBox * Box, struct Vector3f * Point)
{
	double DistanceSquared = BoundingBoxDistanceSquared(Box, Point);

	return (double)sqrt(DistanceSquared);
}

////////////////////////////////////////////////////////////
/// Longest axis of the bounding box
////////////////////////////////////////////////////////////
uint32 BoundingBoxLongestAxis(struct BoundingBox * Box, double * Distance)
{
	uint32 i, Dimension = 0;
	double Distances[3] = { (double)fabs(Box->Bounds[0].x - Box->Bounds[1].x),
						    (double)fabs(Box->Bounds[0].y - Box->Bounds[1].y),
						    (double)fabs(Box->Bounds[0].z - Box->Bounds[1].z) };

	double Temp = Distances[0];

    for (i = 1; i < 3; i++)
	{
		double Dist = max(Distances[i], Temp);
		
		if (Dist > Temp)
		{
			Temp = Dist;
			Dimension = i;
		}
    }

	if (Distance)
		*Distance = Temp;

	return Dimension;
}

////////////////////////////////////////////////////////////
/// Shortest axis of the bounding box
////////////////////////////////////////////////////////////
uint32 BoundingBoxShortestAxis(struct BoundingBox * Box, double * Distance)
{
	uint32 i, Dimension = 0;
	double Distances[3] = { (double)fabs(Box->Bounds[0].x - Box->Bounds[1].x),
						    (double)fabs(Box->Bounds[0].y - Box->Bounds[1].y),
						    (double)fabs(Box->Bounds[0].z - Box->Bounds[1].z) };
	double Temp = Distances[0];

    for (i = 1; i < 3; i++)
	{
		double Dist = min(Distances[i], Temp);
		
		if (Dist < Temp)
		{
			Temp = Dist;
			Dimension = i;
		}
    }

	if (Distance)
		*Distance = Temp;

	return Dimension;
}

////////////////////////////////////////////////////////////
/// Return the distance of an axis of the bounding box
////////////////////////////////////////////////////////////
double BoundingBoxAxisDistance(struct BoundingBox * Box, uint32 Axis)
{
	if (Box && Axis < 3)
	{
		double Distances[3] = { (double)fabs(Box->Bounds[0].x - Box->Bounds[1].x),
							    (double)fabs(Box->Bounds[0].y - Box->Bounds[1].y),
							    (double)fabs(Box->Bounds[0].z - Box->Bounds[1].z) };

		return Distances[Axis];
	}

	return 0.0f;
}