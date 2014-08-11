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

#ifndef WORLD_CAMERA_H
#define WORLD_CAMERA_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Vector.h>
#include <Math/Geometry/Matrix.h>
#include <Math/Geometry/Quaternion.h>
#include <Math/Geometry/Bounding/Frustum.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define CAMERA_DEFAULT_SPRING		16.0f
#define CAMERA_DEFAULT_DAMPING		8.0f
#define CAMERA_DEFAULT_FOVX			80.0f
#define CAMERA_DEFAULT_ZFAR			2500.0f
#define CAMERA_DEFAULT_ZNEAR		1.0f

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct CameraType
{
	bool 				EnableSpring;
	float 				SpringConstant;
    float 				DampingConstant;
    float 				OffsetDistance;
    float 				Heading;
    float 				Pitch;
    float 				Fovx;
    float 				ZNear;
    float 				ZFar;
    struct Vector3f 	Eye;
    struct Vector3f 	Target;
    struct Vector3f 	TargetYAxis;
    struct Vector3f 	XAxis;
    struct Vector3f 	YAxis;
    struct Vector3f		ZAxis;
    struct Vector3f 	ViewDir;
    struct Vector3f		Velocity;
    struct Matrix4f		ViewMatrix;
    struct Matrix4f		ProjMatrix;
	struct Quaternion	Orientation;
	struct FrustumType	Frustum;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create camera
////////////////////////////////////////////////////////////
struct CameraType * CameraCreate();

////////////////////////////////////////////////////////////
/// Destroy camera
////////////////////////////////////////////////////////////
void CameraDestroy(struct CameraType * Camera);

////////////////////////////////////////////////////////////
/// Look camera at a target
////////////////////////////////////////////////////////////
void CameraLookAt(struct CameraType * Camera, struct Vector3f * Target);

////////////////////////////////////////////////////////////
/// Look camera at a target with eye and up vectors
////////////////////////////////////////////////////////////
void CameraLookAtEx(struct CameraType * Camera, struct Vector3f * Eye, struct Vector3f * Target, struct Vector3f * Up);

////////////////////////////////////////////////////////////
/// Set camera perspective
////////////////////////////////////////////////////////////
void CameraPerspective(struct CameraType * Camera, float Fovx, float Aspect, float zNear, float zFar);

////////////////////////////////////////////////////////////
/// Rotate camera
////////////////////////////////////////////////////////////
void CameraRotate(struct CameraType * Camera, float Longitude, float Latitude);

////////////////////////////////////////////////////////////
/// Set camera spring constant
////////////////////////////////////////////////////////////
void CameraSpringConstant(struct CameraType * Camera, float SpringConstant);

////////////////////////////////////////////////////////////
/// Update camera
////////////////////////////////////////////////////////////
void CameraUpdate(struct CameraType * Camera, float ElapsedTime);

////////////////////////////////////////////////////////////
/// Update camera frustum
////////////////////////////////////////////////////////////
void CameraUpdateFrustum(struct CameraType * Camera);

////////////////////////////////////////////////////////////
/// Update camera orientation
////////////////////////////////////////////////////////////
void CameraUpdateOrientation(struct CameraType * Camera, float ElapsedTime);

////////////////////////////////////////////////////////////
/// Update camera view matrix
////////////////////////////////////////////////////////////
void CameraUpdateViewMatrix(struct CameraType * Camera);

////////////////////////////////////////////////////////////
/// Update camera view matrix with elapsed time
////////////////////////////////////////////////////////////
void CameraUpdateViewMatrixEx(struct CameraType * Camera, float ElapsedTime);

#endif // WORLD_CAMERA_H
