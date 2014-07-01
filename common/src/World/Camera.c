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
#include <World/Camera.h>
#include <Math/General.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Update camera view matrix
////////////////////////////////////////////////////////////
struct CameraType * CameraCreate()
{
	struct CameraType * Camera = (struct CameraType*)(MemoryAllocate(sizeof(struct CameraType)));

	if (Camera == NULL)
		return NULL;

	Camera->EnableSpring = true;
    Camera->SpringConstant = CAMERA_DEFAULT_SPRING;
    Camera->DampingConstant = CAMERA_DEFAULT_DAMPING;

    Camera->OffsetDistance = 0.0f;
    Camera->Heading = 0.0f;
    Camera->Pitch = 0.0f;

	Camera->Fovx = CAMERA_DEFAULT_FOVX;
	Camera->ZNear = CAMERA_DEFAULT_ZNEAR;
	Camera->ZFar = CAMERA_DEFAULT_ZFAR;

	Vector3fSetNull(&Camera->Eye);
	Vector3fSetNull(&Camera->Target);
	Vector3fSet(&Camera->TargetYAxis, 0.0f, 1.0f, 0.0f);

	Vector3fSet(&Camera->XAxis, 1.0f, 0.0f, 0.0f);
	Vector3fSet(&Camera->YAxis, 0.0f, 1.0f, 0.0f);
	Vector3fSet(&Camera->ZAxis, 0.0f, 0.0f, 1.0f);
	Vector3fSet(&Camera->ViewDir, 0.0f, 0.0f, -1.0f);

	Vector3fSetNull(&Camera->Velocity);

	Matrix4fIdentity(&Camera->ViewMatrix);
	Matrix4fIdentity(&Camera->ProjMatrix);
	QuaternionIdentity(&Camera->Orientation);

	return Camera;
}

////////////////////////////////////////////////////////////
/// Destroy camera
////////////////////////////////////////////////////////////
void CameraDestroy(struct CameraType * Camera)
{
	MemoryDeallocate(Camera);
}

////////////////////////////////////////////////////////////
/// Look camera at a target
////////////////////////////////////////////////////////////
void CameraLookAt(struct CameraType * Camera, struct Vector3f * Target)
{
	Vector3fCopy(&Camera->Target, Target);
}

////////////////////////////////////////////////////////////
/// Look camera at a target with eye and up vectors
////////////////////////////////////////////////////////////
void CameraLookAtEx(struct CameraType * Camera, struct Vector3f * Eye, struct Vector3f * Target, struct Vector3f * Up)
{
	struct Vector3f Offset;

	Vector3fCopy(&Camera->Eye, Eye);
	Vector3fCopy(&Camera->Target, Target);
	Vector3fCopy(&Camera->TargetYAxis, Up);

	Vector3fCopy(&Camera->ZAxis, Eye);
	Vector3fSubtract(&Camera->ZAxis, Target);
	Vector3fNormalize(&Camera->ZAxis);

	Vector3fOpposite(&Camera->ViewDir, &Camera->ZAxis);

	Vector3fCross(Up, &Camera->ZAxis, &Camera->XAxis);
    Vector3fNormalize(&Camera->XAxis);

	Vector3fCross(&Camera->ZAxis, &Camera->XAxis, &Camera->YAxis);
	Vector3fNormalize(&Camera->YAxis);
	Vector3fNormalize(&Camera->XAxis);

	Camera->ViewMatrix.m[0][0] = Camera->XAxis.x;
    Camera->ViewMatrix.m[1][0] = Camera->XAxis.y;
    Camera->ViewMatrix.m[2][0] = Camera->XAxis.z;
    Camera->ViewMatrix.m[3][0] = -Vector3fDot(&Camera->XAxis, Eye);

    Camera->ViewMatrix.m[0][1] = Camera->YAxis.x;
    Camera->ViewMatrix.m[1][1] = Camera->YAxis.y;
    Camera->ViewMatrix.m[2][1] = Camera->YAxis.z;
    Camera->ViewMatrix.m[3][1] = -Vector3fDot(&Camera->YAxis, Eye);

    Camera->ViewMatrix.m[0][2] = Camera->ZAxis.x;
    Camera->ViewMatrix.m[1][2] = Camera->ZAxis.y;
    Camera->ViewMatrix.m[2][2] = Camera->ZAxis.z;    
    Camera->ViewMatrix.m[3][2] = -Vector3fDot(&Camera->ZAxis, Eye);

	QuaternionFromMatrix(&Camera->Orientation, &Camera->ViewMatrix);

	Vector3fCopy(&Offset, &Camera->Target);
	Vector3fSubtract(&Offset, &Camera->Eye);
	Camera->OffsetDistance = Vector3fLength(&Offset);
}

////////////////////////////////////////////////////////////
/// Set camera perspective
////////////////////////////////////////////////////////////
void CameraPerspective(struct CameraType * Camera, float Fovx, float Aspect, float zNear, float zFar)
{
    double e = 1.0f / tan(degtorad(Fovx) / 2.0f);
    double aspectInv = 1.0f / Aspect;
    double fovy = 2.0f * atan(aspectInv / e);
    double xScale = 1.0f / tan(0.5f * fovy);
    double yScale = xScale / aspectInv;

    Camera->ProjMatrix.m[0][0] = (float)xScale;
    Camera->ProjMatrix.m[0][1] = 0.0f;
    Camera->ProjMatrix.m[0][2] = 0.0f;
    Camera->ProjMatrix.m[0][3] = 0.0f;

    Camera->ProjMatrix.m[1][0] = 0.0f;
    Camera->ProjMatrix.m[1][1] = (float)yScale;
    Camera->ProjMatrix.m[1][2] = 0.0f;
    Camera->ProjMatrix.m[1][3] = 0.0f;

    Camera->ProjMatrix.m[2][0] = 0.0f;
    Camera->ProjMatrix.m[2][1] = 0.0f;
    Camera->ProjMatrix.m[2][2] = (zFar + zNear) / (zNear - zFar);
    Camera->ProjMatrix.m[2][3] = -1.0f;

    Camera->ProjMatrix.m[3][0] = 0.0f;
    Camera->ProjMatrix.m[3][1] = 0.0f;
    Camera->ProjMatrix.m[3][2] = (2.0f * zFar * zNear) / (zNear - zFar);
    Camera->ProjMatrix.m[3][3] = 0.0f;

    Camera->Fovx = Fovx;
    Camera->ZNear = zNear;
    Camera->ZFar = zFar;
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

	// todo: UpdateViewMatrixEx doesn't works properly
    //if (Camera->EnableSpring)
	//{
    //    CameraUpdateViewMatrixEx(Camera, ElapsedTime);
	//}
    //else
	{
		CameraUpdateViewMatrix(Camera);
	}

	CameraUpdateFrustum(Camera);
}

////////////////////////////////////////////////////////////
/// Update camera frustum
////////////////////////////////////////////////////////////
void CameraUpdateFrustum(struct CameraType * Camera)
{
	struct Matrix4f ViewProjection;

	Matrix4fMultiply(&ViewProjection, &Camera->ViewMatrix, &Camera->ProjMatrix);

	FrustumUpdate(&Camera->Frustum, &ViewProjection, Camera->ZFar);

	//FrustumUpdateEx(&Camera->Frustum, &Camera->ViewMatrix, &Camera->ProjMatrix, &ViewProjection, Camera->ZFar);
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
		QuaternionFromAxisAngle(&Rotation, &Camera->TargetYAxis, Camera->Heading);
		QuaternionMultQuaternion(&Rotation, &Camera->Orientation, &Camera->Orientation);
    }

    if (Camera->Pitch != 0.0f)
    {
		QuaternionFromAxisAngle(&Rotation, &Vector3fAxisX, Camera->Pitch); 
		QuaternionMultQuaternion(&Camera->Orientation, &Rotation, &Camera->Orientation);
    }
}

////////////////////////////////////////////////////////////
/// Update camera view matrix
////////////////////////////////////////////////////////////
void CameraUpdateViewMatrix(struct CameraType * Camera)
{
	QuaternionToMatrix(&Camera->Orientation, &Camera->ViewMatrix);

    Vector3fSet(&Camera->XAxis, Camera->ViewMatrix.m[0][0], Camera->ViewMatrix.m[1][0], Camera->ViewMatrix.m[2][0]);
    Vector3fSet(&Camera->YAxis, Camera->ViewMatrix.m[0][1], Camera->ViewMatrix.m[1][1], Camera->ViewMatrix.m[2][1]);
    Vector3fSet(&Camera->ZAxis, Camera->ViewMatrix.m[0][2], Camera->ViewMatrix.m[1][2], Camera->ViewMatrix.m[2][2]);
	Vector3fOpposite(&Camera->ViewDir, &Camera->ZAxis);

	Vector3fCopy(&Camera->Eye, &Camera->ZAxis);
	Vector3fMultiply(&Camera->Eye, Camera->OffsetDistance);
	Vector3fAdd(&Camera->Eye, &Camera->Target);

    Camera->ViewMatrix.m[3][0] = -Vector3fDot(&Camera->XAxis, &Camera->Eye);
    Camera->ViewMatrix.m[3][1] = -Vector3fDot(&Camera->YAxis, &Camera->Eye);
    Camera->ViewMatrix.m[3][2] = -Vector3fDot(&Camera->ZAxis, &Camera->Eye);
}

////////////////////////////////////////////////////////////
/// Update camera view matrix with elapsed time
////////////////////////////////////////////////////////////
void CameraUpdateViewMatrixEx(struct CameraType * Camera, float ElapsedTime)
{
	struct Vector3f IdealPosition, Displacement, SpringAcceleration;

	QuaternionToMatrix(&Camera->Orientation, &Camera->ViewMatrix);

    Vector3fSet(&Camera->XAxis, Camera->ViewMatrix.m[0][0], Camera->ViewMatrix.m[1][0], Camera->ViewMatrix.m[2][0]);
    Vector3fSet(&Camera->YAxis, Camera->ViewMatrix.m[0][1], Camera->ViewMatrix.m[1][1], Camera->ViewMatrix.m[2][1]);
    Vector3fSet(&Camera->ZAxis, Camera->ViewMatrix.m[0][2], Camera->ViewMatrix.m[1][2], Camera->ViewMatrix.m[2][2]);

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

	Vector3fCopy(&IdealPosition, &Camera->ZAxis);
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

	Vector3fCopy(&Camera->ZAxis, &Camera->Eye);
	Vector3fSubtract(&Camera->ZAxis, &Camera->Target);
	Vector3fNormalize(&Camera->ZAxis);

	Vector3fCross(&Camera->TargetYAxis, &Camera->ZAxis, &Camera->XAxis);
	Vector3fNormalize(&Camera->XAxis);

	Vector3fCross(&Camera->ZAxis, &Camera->XAxis, &Camera->YAxis);
	Vector3fNormalize(&Camera->YAxis);

	Matrix4fIdentity(&Camera->ViewMatrix);

    Camera->ViewMatrix.m[0][0] = Camera->XAxis.x;
    Camera->ViewMatrix.m[1][0] = Camera->XAxis.y;
    Camera->ViewMatrix.m[2][0] = Camera->XAxis.z;
    Camera->ViewMatrix.m[3][0] = -Vector3fDot(&Camera->XAxis, &Camera->Eye);

    Camera->ViewMatrix.m[0][1] = Camera->YAxis.x;
    Camera->ViewMatrix.m[1][1] = Camera->YAxis.y;
    Camera->ViewMatrix.m[2][1] = Camera->YAxis.z;
    Camera->ViewMatrix.m[3][1] = -Vector3fDot(&Camera->YAxis, &Camera->Eye);

    Camera->ViewMatrix.m[0][2] = Camera->ZAxis.x;
    Camera->ViewMatrix.m[1][2] = Camera->ZAxis.y;
    Camera->ViewMatrix.m[2][2] = Camera->ZAxis.z;   
    Camera->ViewMatrix.m[3][2] = -Vector3fDot(&Camera->ZAxis, &Camera->Eye);

	Vector3fOpposite(&Camera->ViewDir, &Camera->ZAxis);
}
