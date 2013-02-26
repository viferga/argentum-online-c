#ifndef SCENE_CAMERA_H
#define SCENE_CAMERA_H

#include <Math/Geometry/Vector.h>
#include <Math/Geometry/Matrix.h>
#include <Math/Geometry/Quaternion.h>
#include <Math/Geometry/Bounding/Frustum.h>

#define CAMERA_DEFAULT_SPRING	16.0f
#define CAMERA_DEFAULT_DAMPING	8.0f
#define CAMERA_DEFAULT_FOVX		80.0f
#define CAMERA_DEFAULT_ZFAR		2500.0f
#define CAMERA_DEFAULT_ZNEAR	1.0f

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

struct CameraType * CameraCreate();

void CameraDestroy(struct CameraType * Camera);

void CameraLookAt(struct CameraType * Camera, struct Vector3f * Target);

void CameraLookAtEx(struct CameraType * Camera, struct Vector3f * Eye, struct Vector3f * Target, struct Vector3f * Up);

void CameraPerspective(struct CameraType * Camera, float Fovx, float Aspect, float zNear, float zFar);

void CameraRotate(struct CameraType * Camera, float Longitude, float Latitude);

void CameraSpringConstant(struct CameraType * Camera, float SpringConstant);

void CameraUpdate(struct CameraType * Camera, float ElapsedTime);

void CameraUpdateFrustum(struct CameraType * Camera);



#endif // SCENE_CAMERA_H