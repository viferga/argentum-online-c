////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Terrain/Frustum.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

void FrustumConstruct(struct FrustumType * Frustum, float ScreenDepth, struct Matrix4x4f * Projection, struct Matrix4x4f * View)
{
	float MinimumZ, R;
	struct Matrix4x4f Matrix = {{0}};

	// Calculate the minimum Z distance in the frustum
	MinimumZ = -Projection->m[4][3] / Projection->m[3][3];
	R = ScreenDepth / (ScreenDepth - MinimumZ);
	Projection->m[3][3] = R;
	Projection->m[4][3] = -R * MinimumZ;

	// Create the frustum matrix from the view matrix and updated projection matrix
	Matrix4x4fMultiply(&Matrix, View, Projection);

	// Calculate near plane of frustum
	Frustum->Planes[FRUSTUM_NEAR].a = Matrix.m[0][3] + Matrix.m[0][2];
	Frustum->Planes[FRUSTUM_NEAR].b = Matrix.m[1][3] + Matrix.m[1][2];
	Frustum->Planes[FRUSTUM_NEAR].c = Matrix.m[2][3] + Matrix.m[2][2];
	Frustum->Planes[FRUSTUM_NEAR].d = Matrix.m[3][3] + Matrix.m[3][2];
	PlaneNormalize(&Frustum->Planes[0], &Frustum->Planes[0]);

	// Calculate far plane of frustum
	Frustum->Planes[FRUSTUM_FAR].a = Matrix.m[0][3] - Matrix.m[0][2]; 
	Frustum->Planes[FRUSTUM_FAR].b = Matrix.m[1][3] - Matrix.m[1][2];
	Frustum->Planes[FRUSTUM_FAR].c = Matrix.m[2][3] - Matrix.m[2][2];
	Frustum->Planes[FRUSTUM_FAR].d = Matrix.m[3][3] - Matrix.m[3][2];
	PlaneNormalize(&Frustum->Planes[1], &Frustum->Planes[1]);

	// Calculate left plane of frustum
	Frustum->Planes[2].a = Matrix.m[0][3] + Matrix.m[0][0]; 
	Frustum->Planes[2].b = Matrix.m[1][3] + Matrix.m[1][0];
	Frustum->Planes[2].c = Matrix.m[2][3] + Matrix.m[2][0];
	Frustum->Planes[2].d = Matrix.m[3][3] + Matrix.m[3][0];
	PlaneNormalize(&Frustum->Planes[2], &Frustum->Planes[2]);

	// Calculate right plane of frustum
	Frustum->Planes[3].a = Matrix.m[0][3] - Matrix.m[0][0]; 
	Frustum->Planes[3].b = Matrix.m[1][3] - Matrix.m[1][0];
	Frustum->Planes[3].c = Matrix.m[2][3] - Matrix.m[2][0];
	Frustum->Planes[3].d = Matrix.m[3][3] - Matrix.m[3][0];
	PlaneNormalize(&Frustum->Planes[3], &Frustum->Planes[3]);

	// Calculate top plane of frustum
	Frustum->Planes[4].a = Matrix.m[0][3] - Matrix.m[0][1]; 
	Frustum->Planes[4].b = Matrix.m[1][3] - Matrix.m[1][1];
	Frustum->Planes[4].c = Matrix.m[2][3] - Matrix.m[2][1];
	Frustum->Planes[4].d = Matrix.m[3][3] - Matrix.m[3][1];
	PlaneNormalize(&Frustum->Planes[4], &Frustum->Planes[4]);

	// Calculate bottom plane of frustum
	Frustum->Planes[5].a = Matrix.m[0][3] + Matrix.m[0][1];
	Frustum->Planes[5].b = Matrix.m[1][3] + Matrix.m[1][1];
	Frustum->Planes[5].c = Matrix.m[2][3] + Matrix.m[2][1];
	Frustum->Planes[5].d = Matrix.m[3][3] + Matrix.m[3][1];
	PlaneNormalize(&Frustum->Planes[5], &Frustum->Planes[5]);
}

bool FrustumCheckPoint(struct FrustumType * Frustum, float X, float Y, float Z)
{
	UInt32 i;

	// Check if the point is inside all six planes of the view frustum
	for (i = 0; i < FRUSTUM_PLANES_SIZE; i++) 
	{
		struct Vector3f Vector = { X, Y, Z };

		if (PlaneDotCoord(&Frustum->Planes[i], &Vector) < 0.0f)
			return false;
	}

	return true;
}

bool FrustumCheckCube(struct FrustumType * Frustum, float CenterX, float CenterY, float CenterZ, float Radius)
{
	UInt32 i;

	// Check if any one point of the cube is in the view frustum
	for (i = 0; i < FRUSTUM_PLANES_SIZE; i++) 
	{
		struct Vector3f VectorAux;

		Vector3fSet(&VectorAux, CenterX - Radius, CenterY - Radius, CenterZ - Radius);

		if (PlaneDotCoord(&Frustum->Planes[i], &VectorAux) >= 0.0f)
			continue;

		Vector3fSet(&VectorAux, CenterX + Radius, CenterY - Radius, CenterZ - Radius);
		
		if (PlaneDotCoord(&Frustum->Planes[i], &VectorAux) >= 0.0f)
			continue;

		Vector3fSet(&VectorAux, CenterX - Radius, CenterY + Radius, CenterZ - Radius);

		if (PlaneDotCoord(&Frustum->Planes[i], &VectorAux) >= 0.0f)
			continue;

		Vector3fSet(&VectorAux, CenterX + Radius, CenterY + Radius, CenterZ - Radius);

		if (PlaneDotCoord(&Frustum->Planes[i], &VectorAux) >= 0.0f)
			continue;

		Vector3fSet(&VectorAux, CenterX - Radius, CenterY - Radius, CenterZ + Radius);

		if (PlaneDotCoord(&Frustum->Planes[i], &VectorAux) >= 0.0f)
			continue;

		Vector3fSet(&VectorAux, CenterX + Radius, CenterY - Radius, CenterZ + Radius);

		if (PlaneDotCoord(&Frustum->Planes[i], &VectorAux) >= 0.0f)
			continue;

		Vector3fSet(&VectorAux, CenterX - Radius, CenterY + Radius, CenterZ + Radius);

		if (PlaneDotCoord(&Frustum->Planes[i], &VectorAux) >= 0.0f)
			continue;

		Vector3fSet(&VectorAux, CenterX + Radius, CenterY + Radius, CenterZ + Radius);
		
		if (PlaneDotCoord(&Frustum->Planes[i], &VectorAux) >= 0.0f)
			continue;

		return false;
	}

	return true;
}

bool FrustumCheckSphere(struct FrustumType * Frustum, float CenterX, float CenterY, float CenterZ, float Radius)
{
	UInt32 i;

	// Check if the radius of the sphere is inside the view frustum
	for (i = 0; i < FRUSTUM_PLANES_SIZE; i++) 
	{
		struct Vector3f Vector = { CenterX, CenterY, CenterZ };

		if (PlaneDotCoord(&Frustum->Planes[i], &Vector) < -Radius)
		{
			return false;
		}
	}

	return true;
}

bool FrustumCheckRectangle(struct FrustumType * Frustum, float CenterX, float CenterY, float CenterZ, float SizeX, float SizeY, float SizeZ)
{
	UInt32 i;

	// Check if any of the 6 planes of the rectangle are inside the view frustum
	for (i = 0; i < FRUSTUM_PLANES_SIZE; i++)
	{
		struct Vector3f VectorAux;

		Vector3fSet(&VectorAux, CenterX - SizeX, CenterY - SizeY, CenterZ - SizeZ);

		if (PlaneDotCoord(&Frustum->Planes[i], &VectorAux) >= 0.0f)
			continue;

		Vector3fSet(&VectorAux, CenterX + SizeX, CenterY - SizeY, CenterZ - SizeZ);

		if (PlaneDotCoord(&Frustum->Planes[i], &VectorAux) >= 0.0f)
			continue;

		Vector3fSet(&VectorAux, CenterX - SizeX, CenterY + SizeY, CenterZ - SizeZ);

		if (PlaneDotCoord(&Frustum->Planes[i], &VectorAux) >= 0.0f)
			continue;

		Vector3fSet(&VectorAux, CenterX - SizeX, CenterY - SizeY, CenterZ + SizeZ);

		if (PlaneDotCoord(&Frustum->Planes[i], &VectorAux) >= 0.0f)
			continue;

		Vector3fSet(&VectorAux, CenterX + SizeX, CenterY + SizeY, CenterZ - SizeZ);

		if (PlaneDotCoord(&Frustum->Planes[i], &VectorAux) >= 0.0f)
			continue;

		Vector3fSet(&VectorAux, CenterX + SizeX, CenterY - SizeY, CenterZ + SizeZ);

		if (PlaneDotCoord(&Frustum->Planes[i], &VectorAux) >= 0.0f)
			continue;

		Vector3fSet(&VectorAux, CenterX - SizeX, CenterY + SizeY, CenterZ + SizeZ);

		if (PlaneDotCoord(&Frustum->Planes[i], &VectorAux) >= 0.0f)
			continue;

		Vector3fSet(&VectorAux, CenterX + SizeX, CenterY + SizeY, CenterZ + SizeZ);

		if (PlaneDotCoord(&Frustum->Planes[i], &VectorAux) >= 0.0f)
			continue;

		return false;
	}

	return true;
}

