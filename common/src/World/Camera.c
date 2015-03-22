/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//  A cross-platform mmorpg which keeps the original essence of
//  Argentum Online created by Pablo Ignacio Marquez (Gulfas Morgolock),
//  as combats, magics, guilds, although it has new implementations such as
//  3D graphics engine, new gameplay, and a better performance, among others.
//
//  Copyright (C) 2009-2014 Vicente Ferrer Garcia (Parra) - vic798@gmail.com
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU Affero General Public License as
//  published by the Free Software Foundation, either version 3 of the
//  License, or (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU Affero General Public License for more details.
//
//  You should have received a copy of the GNU Affero General Public License
//  along with this program.  If not, see <http://www.gnu.org/licenses/> or
//  <http://www.affero.org/oagpl.html>.
/////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <System/Memory/General.h>
#include <System/Mutex.h>

#include <World/Camera.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct CameraType
{
	struct Vector3f			AxisX;
	struct Vector3f			AxisY;
	struct Vector3f			AxisZ;

	struct Vector3f			ViewDirection;

	bool 					EnableSpring;
	float 					SpringConstant;
	float 					DampingConstant;

	float 					OffsetDistance;
	float 					Heading;
	float 					Pitch;

	float 					FovX;
	float 					Near;
	float 					Far;

	struct Vector3f			Eye;
	struct Vector3f			Target;
	struct Vector3f			TargetAxisY;

	struct Vector3f			Velocity;
	
	struct Matrix4f			ViewMatrix;
	struct Matrix4f			ProjectionMatrix;
	struct Matrix4f			ViewProjectionMatrix;
	Mutex					MatrixMutex;
	bool					UpdateMatrix;

	struct Quaternion		Orientation;
	
	struct FrustumType *	Frustum;
	Mutex					FrustumMutex;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Update camera view matrix
////////////////////////////////////////////////////////////
struct CameraType * CameraCreate()
{
	struct CameraType * Camera = (struct CameraType*)MemoryAllocate(sizeof(struct CameraType));

	if (Camera != NULL)
	{
		// Initialize axis
		Vector3fSet(&Camera->AxisX, 1.0f, 0.0f, 0.0f);
		Vector3fSet(&Camera->AxisY, 0.0f, 1.0f, 0.0f);
		Vector3fSet(&Camera->AxisZ, 0.0f, 0.0f, 1.0f);

		// Initialize view direction
		Vector3fSet(&Camera->ViewDirection, 0.0f, 0.0f, -1.0f);

		// Initialize default constants
		Camera->EnableSpring = true;
		Camera->SpringConstant = CAMERA_DEFAULT_SPRING;
		Camera->DampingConstant = CAMERA_DEFAULT_DAMPING;

		// Initialize rotation properties
		Camera->OffsetDistance = 0.0f;
		Camera->Heading = 0.0f;
		Camera->Pitch = 0.0f;

		// Initialize perspective properties
		Camera->FovX = CAMERA_DEFAULT_FOVX;
		Camera->Near = CAMERA_DEFAULT_ZNEAR;
		Camera->Far = CAMERA_DEFAULT_ZFAR;

		// Initialize target related vectors
		Vector3fSetNull(&Camera->Eye);
		Vector3fSetNull(&Camera->Target);
		Vector3fSet(&Camera->TargetAxisY, 0.0f, 1.0f, 0.0f);

		// Initialize velocity (todo: integration with component system?)
		Vector3fSetNull(&Camera->Velocity);

		// Initialize matrix
		Matrix4fIdentity(&Camera->ViewMatrix);
		Matrix4fIdentity(&Camera->ProjectionMatrix);
		Matrix4fIdentity(&Camera->ViewProjectionMatrix);

		Camera->UpdateMatrix = false;

		// Initialize orientation
		QuaternionIdentity(&Camera->Orientation);

		// Create view frustum culling
		Camera->Frustum = FrustumCreate();

		// Initialize matrix mutex
		MutexInitialize(&Camera->MatrixMutex);

		// Initialize frustum mutex
		MutexInitialize(&Camera->FrustumMutex);

		return Camera;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy camera
////////////////////////////////////////////////////////////
void CameraDestroy(struct CameraType * Camera)
{
	if (Camera)
	{
		// Destroy frustum
		FrustumDestroy(Camera->Frustum);

		// Destroy matrix mutex
		MutexInitialize(&Camera->MatrixMutex);

		// Destroy frustum mutex
		MutexInitialize(&Camera->FrustumMutex);

		// Clear camera memory
		MemoryDeallocate(Camera);
	}
}

////////////////////////////////////////////////////////////
/// Get frustum from camera
////////////////////////////////////////////////////////////
void CameraGetFrustum(struct CameraType * Camera, struct FrustumType * Frustum)
{
	if (Camera)
	{
		MutexLock(&Camera->FrustumMutex);

		FrustumCopy(Frustum, Camera->Frustum);

		MutexUnlock(&Camera->FrustumMutex);
	}
}

////////////////////////////////////////////////////////////
/// Look camera at a target
////////////////////////////////////////////////////////////
void CameraLookAtTarget(struct CameraType * Camera, struct Vector3f * Target)
{
	Vector3fCopy(&Camera->Target, Target);

	Camera->UpdateMatrix = true;
}

////////////////////////////////////////////////////////////
/// Look camera at a target with eye and up vectors
////////////////////////////////////////////////////////////
void CameraLookAt(struct CameraType * Camera, struct Vector3f * Eye, struct Vector3f * Target, struct Vector3f * Up)
{
	struct Vector3f Offset;

	// Get eye, target and target y axis
	Vector3fCopy(&Camera->Eye, Eye);
	Vector3fCopy(&Camera->Target, Target);
	Vector3fCopy(&Camera->TargetAxisY, Up);

	// Calculate z axis from eye minus target
	Vector3fSubtractEx(&Camera->AxisZ, Eye, Target);
	Vector3fNormalize(&Camera->AxisZ);

	// Get view direction, oposite to z axis
	Vector3fOpposite(&Camera->ViewDirection, &Camera->AxisZ);

	// Calculate x axis from up and z axis cross product
	Vector3fCross(Up, &Camera->AxisZ, &Camera->AxisX);
    Vector3fNormalize(&Camera->AxisX);

	// Calculate y axis from z and x axis cross product
	Vector3fCross(&Camera->AxisZ, &Camera->AxisX, &Camera->AxisY);
	Vector3fNormalize(&Camera->AxisY);
	Vector3fNormalize(&Camera->AxisX);

	// Update view matrix
	Camera->ViewMatrix.m[0][0] = Camera->AxisX.x;
    Camera->ViewMatrix.m[1][0] = Camera->AxisX.y;
    Camera->ViewMatrix.m[2][0] = Camera->AxisX.z;
    Camera->ViewMatrix.m[3][0] = -Vector3fDot(&Camera->AxisX, Eye);

    Camera->ViewMatrix.m[0][1] = Camera->AxisY.x;
    Camera->ViewMatrix.m[1][1] = Camera->AxisY.y;
    Camera->ViewMatrix.m[2][1] = Camera->AxisY.z;
    Camera->ViewMatrix.m[3][1] = -Vector3fDot(&Camera->AxisY, Eye);

    Camera->ViewMatrix.m[0][2] = Camera->AxisZ.x;
    Camera->ViewMatrix.m[1][2] = Camera->AxisZ.y;
    Camera->ViewMatrix.m[2][2] = Camera->AxisZ.z;    
    Camera->ViewMatrix.m[3][2] = -Vector3fDot(&Camera->AxisZ, Eye);

	// Get orientation from view matrix
	QuaternionFromMatrix(&Camera->Orientation, &Camera->ViewMatrix);

	// Calculate offset distance
	Vector3fSubtractEx(&Offset, Target, Eye);
	Camera->OffsetDistance = Vector3fLength(&Offset);

	Camera->UpdateMatrix = true;
}

////////////////////////////////////////////////////////////
/// Set camera perspective
////////////////////////////////////////////////////////////
void CameraPerspective(struct CameraType * Camera, float FovX, float Aspect, float Near, float Far)
{
	// Calculate fov y and scale
	float AspectInv = 1.0f / Aspect;
	float FovY = 2.0f * atanf(AspectInv / (1.0f / tanf(degtorad(FovX) / 2.0f)));
	float ScaleX = 1.0f / tanf(0.5f * FovY);
	float ScaleY = ScaleX / AspectInv;

	// Calculate projection matrix
    Camera->ProjectionMatrix.m[0][0] = ScaleX;
    Camera->ProjectionMatrix.m[0][1] = 0.0f;
    Camera->ProjectionMatrix.m[0][2] = 0.0f;
    Camera->ProjectionMatrix.m[0][3] = 0.0f;

    Camera->ProjectionMatrix.m[1][0] = 0.0f;
    Camera->ProjectionMatrix.m[1][1] = ScaleY;
    Camera->ProjectionMatrix.m[1][2] = 0.0f;
    Camera->ProjectionMatrix.m[1][3] = 0.0f;

    Camera->ProjectionMatrix.m[2][0] = 0.0f;
    Camera->ProjectionMatrix.m[2][1] = 0.0f;
    Camera->ProjectionMatrix.m[2][2] = (Far + Near) / (Near - Far);
    Camera->ProjectionMatrix.m[2][3] = -1.0f;

    Camera->ProjectionMatrix.m[3][0] = 0.0f;
    Camera->ProjectionMatrix.m[3][1] = 0.0f;
    Camera->ProjectionMatrix.m[3][2] = (2.0f * Far * Near) / (Near - Far);
    Camera->ProjectionMatrix.m[3][3] = 0.0f;

	// Update perspective properties
    Camera->FovX = FovX;
    Camera->Near = Near;
    Camera->Far = Far;

	Camera->UpdateMatrix = true;
}

////////////////////////////////////////////////////////////
/// Rotate camera
////////////////////////////////////////////////////////////
void CameraRotate(struct CameraType * Camera, float Longitude, float Latitude)
{
    Camera->Heading = -Longitude;
    Camera->Pitch = -Latitude;
}

////////////////////////////////////////////////////////////
/// Set camera spring constant
////////////////////////////////////////////////////////////
void CameraSpringConstant(struct CameraType * Camera, float SpringConstant)
{
    // We're using a critically damped spring system where the damping ratio
    // is equal to one
    //
    // damping ratio = Camera->DampingConstant / (2.0f * sqrtf(Camera->SpringConstant))

    Camera->SpringConstant = SpringConstant;
    Camera->DampingConstant = 2.0f * sqrtf(SpringConstant);
}

////////////////////////////////////////////////////////////
/// Update camera
////////////////////////////////////////////////////////////
void CameraUpdate(struct CameraType * Camera, float ElapsedTime)
{
	CameraUpdateOrientation(Camera, ElapsedTime);

	//if (Camera->UpdateMatrix == true)
	{
		// todo: UpdateViewMatrixEx doesn't works properly
		//if (Camera->EnableSpring)
		//{
		//    CameraUpdateViewMatrixEx(Camera, ElapsedTime);
		//}
		//else
		//{
		CameraUpdateViewMatrix(Camera);
		//}

		CameraUpdateFrustum(Camera);

		Camera->UpdateMatrix = false;
	}
}

////////////////////////////////////////////////////////////
/// Update camera frustum
////////////////////////////////////////////////////////////
void CameraUpdateFrustum(struct CameraType * Camera)
{
	struct FrustumType Frustum;

	// Update frustum planes
	FrustumUpdate(&Frustum, &Camera->ViewProjectionMatrix, Camera->Far);

	//FrustumUpdateEx(&Frustum, &Camera->ViewMatrix, &Camera->ProjectionMatrix, &Camera->ViewProjectionMatrix, Camera->ZFar);

	// Copy frustum
	MutexLock(&Camera->FrustumMutex);

	FrustumCopy(Camera->Frustum, &Frustum);

	MutexUnlock(&Camera->FrustumMutex);
}

////////////////////////////////////////////////////////////
/// Update camera orientation
////////////////////////////////////////////////////////////
void CameraUpdateOrientation(struct CameraType * Camera, float ElapsedTime)
{
	struct Quaternion Rotation;

	QuaternionIdentity(&Rotation);

    Camera->Pitch   *= ElapsedTime;
    Camera->Heading *= ElapsedTime;

    if (Camera->Heading != 0.0f)
    {
		QuaternionFromAxisAngle(&Rotation, &Camera->TargetAxisY, Camera->Heading);
		QuaternionMultQuaternion(&Rotation, &Camera->Orientation, &Camera->Orientation);

		Camera->UpdateMatrix = true;
    }

    if (Camera->Pitch != 0.0f)
    {
		QuaternionFromAxisAngle(&Rotation, &Vector3fAxisX, Camera->Pitch); 
		QuaternionMultQuaternion(&Camera->Orientation, &Rotation, &Camera->Orientation);

		Camera->UpdateMatrix = true;
    }
}

////////////////////////////////////////////////////////////
/// Update camera view matrix
////////////////////////////////////////////////////////////
void CameraUpdateViewMatrix(struct CameraType * Camera)
{
	struct Vector3f ScaledAxisZ;

	// Get view matrix from orientation
	QuaternionToMatrix(&Camera->Orientation, &Camera->ViewMatrix);

	// Get axis from view matrix
    Vector3fSet(&Camera->AxisX, Camera->ViewMatrix.m[0][0], Camera->ViewMatrix.m[1][0], Camera->ViewMatrix.m[2][0]);
    Vector3fSet(&Camera->AxisY, Camera->ViewMatrix.m[0][1], Camera->ViewMatrix.m[1][1], Camera->ViewMatrix.m[2][1]);
    Vector3fSet(&Camera->AxisZ, Camera->ViewMatrix.m[0][2], Camera->ViewMatrix.m[1][2], Camera->ViewMatrix.m[2][2]);

	// Calculate view direction
	Vector3fOpposite(&Camera->ViewDirection, &Camera->AxisZ);

	// Calculate eye vector
	Vector3fMultiplyEx(&ScaledAxisZ, &Camera->AxisZ, Camera->OffsetDistance);
	Vector3fAddEx(&Camera->Eye, &Camera->Target, &ScaledAxisZ);

	// Update view matrix
    Camera->ViewMatrix.m[3][0] = -Vector3fDot(&Camera->AxisX, &Camera->Eye);
    Camera->ViewMatrix.m[3][1] = -Vector3fDot(&Camera->AxisY, &Camera->Eye);
    Camera->ViewMatrix.m[3][2] = -Vector3fDot(&Camera->AxisZ, &Camera->Eye);

	// Obtain view projection matrix
	MutexLock(&Camera->MatrixMutex);

	Matrix4fMultiply(&Camera->ViewProjectionMatrix, &Camera->ViewMatrix, &Camera->ProjectionMatrix);

	MutexUnlock(&Camera->MatrixMutex);
}

////////////////////////////////////////////////////////////
/// Update camera view matrix with elapsed time
////////////////////////////////////////////////////////////
void CameraUpdateViewMatrixEx(struct CameraType * Camera, float ElapsedTime)
{
	struct Vector3f IdealPosition, Displacement, SpringAcceleration;

	QuaternionToMatrix(&Camera->Orientation, &Camera->ViewMatrix);

    Vector3fSet(&Camera->AxisX, Camera->ViewMatrix.m[0][0], Camera->ViewMatrix.m[1][0], Camera->ViewMatrix.m[2][0]);
    Vector3fSet(&Camera->AxisY, Camera->ViewMatrix.m[0][1], Camera->ViewMatrix.m[1][1], Camera->ViewMatrix.m[2][1]);
    Vector3fSet(&Camera->AxisZ, Camera->ViewMatrix.m[0][2], Camera->ViewMatrix.m[1][2], Camera->ViewMatrix.m[2][2]);

    // Calculate the new camera position. The 'IdealPosition' is where the
    // camera should be position. The camera should be positioned directly
    // behind the target at the required offset distance. What we're doing here
    // is rather than have the camera immediately snap to the 'IdealPosition'
    // we slowly move the camera towards the 'IdealPosition' using a spring
    // system.
    //
    // References:
    //   Stone, Jonathan, "Third-Person Camera Navigation," Game Programming
    //     Gems 4, Andrew Kirmse, Editor, Charles River Media, Inc., 2004.

	Vector3fCopy(&IdealPosition, &Camera->AxisZ);
	Vector3fMultiply(&IdealPosition, Camera->OffsetDistance);
	Vector3fAdd(&IdealPosition, &Camera->Target);

	Vector3fCopy(&Displacement, &Camera->Eye);
	Vector3fSubtract(&Displacement, &IdealPosition);

	Vector3fMultiply(&Displacement, -Camera->SpringConstant);
	Vector3fCopy(&SpringAcceleration, &Camera->Velocity);
	Vector3fMultiply(&SpringAcceleration, Camera->DampingConstant);
	Vector3fSubtractEx(&SpringAcceleration, &Displacement, &SpringAcceleration);
	Vector3fMultiply(&SpringAcceleration, ElapsedTime);

	Vector3fAdd(&Camera->Velocity, &SpringAcceleration);
	Vector3fMultiplyEx(&Camera->Eye, &Camera->Velocity, ElapsedTime);

    // The view matrix is always relative to the camera's current position
    // 'Eye'. Since a spring system is being used here 'Eye' will be
    // relative to 'IdealPosition'. When the camera is no longer being
    // moved 'Eye' will become the same as 'IdealPosition'. The local
    // x, y, and z axes that were extracted from the camera's orientation
    // 'm_orienation' is correct for the 'IdealPosition' only. We need
    // to recompute these axes so that they're relative to 'Eye'. Once
    // that's done we can use those axes to reconstruct the view matrix.

	Vector3fCopy(&Camera->AxisZ, &Camera->Eye);
	Vector3fSubtract(&Camera->AxisZ, &Camera->Target);
	Vector3fNormalize(&Camera->AxisZ);

	Vector3fCross(&Camera->TargetAxisY, &Camera->AxisZ, &Camera->AxisX);
	Vector3fNormalize(&Camera->AxisX);

	Vector3fCross(&Camera->AxisZ, &Camera->AxisX, &Camera->AxisY);
	Vector3fNormalize(&Camera->AxisY);

	Matrix4fIdentity(&Camera->ViewMatrix);

    Camera->ViewMatrix.m[0][0] = Camera->AxisX.x;
    Camera->ViewMatrix.m[1][0] = Camera->AxisX.y;
    Camera->ViewMatrix.m[2][0] = Camera->AxisX.z;
    Camera->ViewMatrix.m[3][0] = -Vector3fDot(&Camera->AxisX, &Camera->Eye);

    Camera->ViewMatrix.m[0][1] = Camera->AxisY.x;
    Camera->ViewMatrix.m[1][1] = Camera->AxisY.y;
    Camera->ViewMatrix.m[2][1] = Camera->AxisY.z;
    Camera->ViewMatrix.m[3][1] = -Vector3fDot(&Camera->AxisY, &Camera->Eye);

    Camera->ViewMatrix.m[0][2] = Camera->AxisZ.x;
    Camera->ViewMatrix.m[1][2] = Camera->AxisZ.y;
    Camera->ViewMatrix.m[2][2] = Camera->AxisZ.z;   
    Camera->ViewMatrix.m[3][2] = -Vector3fDot(&Camera->AxisZ, &Camera->Eye);

	Vector3fOpposite(&Camera->ViewDirection, &Camera->AxisZ);

	// Obtain view projection matrix
	MutexLock(&Camera->MatrixMutex);

	Matrix4fMultiply(&Camera->ViewProjectionMatrix, &Camera->ViewMatrix, &Camera->ProjectionMatrix);

	MutexUnlock(&Camera->MatrixMutex);
}

////////////////////////////////////////////////////////////
/// Apply view projection matrix to the matrix stack
////////////////////////////////////////////////////////////
void CameraGetMatrix(struct CameraType * Camera, struct Matrix4f * ViewProjectionMatrix)
{
	MutexLock(&Camera->MatrixMutex);

	Matrix4fCopy(ViewProjectionMatrix, &Camera->ViewProjectionMatrix);

	MutexUnlock(&Camera->MatrixMutex);
}
