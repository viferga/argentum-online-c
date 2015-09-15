/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//  A cross-platform mmorpg which keeps the original essence of
//  Argentum Online created by Pablo Ignacio Marquez (Gulfas Morgolock),
//  as combats, magics, guilds, although it has new implementations such as
//  3D graphics engine, new gameplay, and a better performance, among others.
//
//  Copyright (C) 2009-2015 Vicente Ferrer Garcia (Parra) - vic798@gmail.com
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

#ifndef WORLD_CAMERA_TRANSFORM_H
#define WORLD_CAMERA_TRANSFORM_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <World/Entity.h>
// #include <System/Mutex.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct CameraComponentTransformData
{
	float 					OffsetDistance;
	float 					Heading;
	float 					Pitch;

	struct Matrix4f			ViewMatrix;
	struct Matrix4f			ProjectionMatrix;
	struct Matrix4f			ViewProjectionMatrix;
	//  Mutex					MatrixMutex;

	struct Quaternion		Orientation;
};

struct CameraComponentTransformType
{
	//< Look at target
	void (*Move)(struct EntityType * Entity, struct Vector3f * Target);

	//< Rotate camera
	void (*Rotate)(struct EntityType * Entity, float Longitude, float Latitude);

	//< Set projection matrix
	void (*Projection)(struct EntityType * Entity, float ScaleX, float ScaleY, float Near, float Far);

	//< Set view matrix
	void (*View)(struct EntityType * Entity);

	//< Update camera
	void (*Update)(struct EntityType * Entity, float Elapsed);
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize transform components
////////////////////////////////////////////////////////////
bool CameraFactoryInitializeTransform();

////////////////////////////////////////////////////////////
/// Destroy transform component pool of camera factory
////////////////////////////////////////////////////////////
void CameraFactoryDestroyTransform();

////////////////////////////////////////////////////////////
/// Return the camera transform implementation attributes
////////////////////////////////////////////////////////////
const void * CameraComponentTransformAttr();

////////////////////////////////////////////////////////////
/// Return the camera transform implementation
////////////////////////////////////////////////////////////
const struct ComponentImplType * CameraComponentTransformImpl();

#endif // WORLD_CAMERA_TRANSFORM_H
