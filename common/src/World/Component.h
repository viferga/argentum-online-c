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

#ifndef WORLD_COMPONENT_H
#define WORLD_COMPONENT_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <World/Build.h>
#include <World/Entity.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define COMPONENT_DATA_BASE				0x00
#define COMPONENT_DATA_TRANSFORM		0x01
#define COMPONENT_DATA_COLLISION		0x02
#define COMPONENT_DATA_COLLISION_BOX	0x03
#define COMPONENT_DATA_COLLISION_SPHERE	0x04
#define COMPONENT_DATA_PHYSICS			0x05
#define COMPONENT_DATA_RENDER			0x06
#define COMPONENT_DATA_OCCLUSION		0x07
#define COMPONENT_DATA_SOUND			0x08

#define COMPONENT_DATA_SIZE				0x09

#define COMPONENT_TYPE_BASE				0x00
#define COMPONENT_TYPE_TRANSFORM		0x01
#define COMPONENT_TYPE_COLLISION		0x02
#define COMPONENT_TYPE_ANIMATION		0x03
#define COMPONENT_TYPE_PHYSICS			0x04
#define COMPONENT_TYPE_RENDER			0x05
#define COMPONENT_TYPE_OCCLUSION		0x06
#define COMPONENT_TYPE_SOUND			0x07

#define COMPONENT_TYPE_SIZE				0x08

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct ComponentBaseData
{
	uint8						Impl[1];
};

struct ComponentTransformData
{
	struct Vector3f				Position;
	struct Quaternion			Rotation;
	struct Vector3f				Scale;

	struct Vector3f				Right;
    struct Vector3f				Up;
    struct Vector3f				Forward;

    struct Vector3f				EulerOrient;
    struct Vector3f				EulerRotate;

    bool						ConstrainedToWorldYAxis;

	struct Matrix4f				WorldMatrix;
};

struct ComponentCollisionData
{
	uint8						Impl[1];
};

struct ComponentCollisionBoxData
{
	struct BoundingBox *		Box;
};

struct ComponentCollisionSphereData
{
	struct BoundingSphere *		Sphere;
};

struct ComponentAnimationData
{
	uint8						Impl[1];
};

struct ComponentPhysicsData
{
    struct Vector3f				Velocity;
	struct Vector3f				Acceleration;
	struct Vector3f				Force;
	float						Mass;
	uint8						Impl[1];
};

struct ComponentRenderData
{
	uint8						Impl[1];
};

struct ComponentOcclusionData
{
	uint8						Impl[1];
};

struct ComponentSoundData
{
	uinteger					Index;
	bool						Loop;
	struct Vector3f				Origin;
};

struct ComponentBaseType
{
	//< Creates entity with component attached to it
	struct EntityType * (*Create)(struct EntityType * Entity, void * Data);

	//< Destroy a component of an entity
	void (*Destroy)(struct EntityType * Entity);
};

struct ComponentTransformType
{
	//< Update transform component data of an entity
	void (*Update)(struct EntityType * Entity, float ElapsedTime);

	//< Change position of a component
	void (*Move)(struct EntityType * Entity, float x, float y, float z);

	//< Change scale of a component
	void (*Scale)(struct EntityType * Entity, float x, float y, float z);

	//< Change orientation of a component
	void (*Orient)(struct EntityType * Entity, float Heading, float Pitch, float Roll);

	//< Change rotation of a component
	void (*Rotate)(struct EntityType * Entity, float Heading, float Pitch, float Roll);

	//< Modify world matrix of a component
	void (*Matrix)(struct EntityType * Entity, struct Matrix4f * WorldMatrix);
};

struct ComponentCollisionType
{
	//< Update collision data of an entity
	void (*Update)(struct EntityType * Entity, float ElapsedTime);

	//< Callback if there was a collision
	void (*Callback)(struct EntityType * Entity);
};

struct ComponentAnimationType
{
	//< Updates animation component data
	void (*Animate)(struct EntityType * Entity, float ElapsedTime);
};

struct ComponentPhysicsType
{
	//< Simulate physics of an entity
	void (*Generate)(struct EntityType * Entity, float ElapsedTime);

	//< Change velocity
	void (*Velocity)(struct EntityType * Entity, float x, float y, float z);
};

struct ComponentRenderType
{
	//< Draw an entity
	void (*Draw)(struct EntityType * Entity);
};

struct ComponentOcclusionType
{
	//< Calculate occlusion of an entity
	void (*Calculate)(struct EntityType * Entity);

	//< Build the occlusion when data is precalculated
	void (*Build)(struct EntityType * Entity);
};

struct ComponentSoundType
{
	//< Play sound of component
	void (*Play)(struct EntityType * Entity);

	//< Stop sound of component
	void (*Stop)(struct EntityType * Entity);

	//< Set a new stream sound to the component
	void (*Stream)(struct EntityType * Entity, uinteger Index);

	//< Set origin of sound component
	void (*Origin)(struct EntityType * Entity, float x, float y, float z);
};

union ComponentAttributesType
{
	struct ComponentTransformType *		Transform;
	struct ComponentCollisionType *		Collision;
	struct ComponentAnimationType *		Animation;
	struct ComponentPhysicsType *		Physics;
	struct ComponentRenderType *		Render;
	struct ComponentOcclusionType *		Occlusion;
	struct ComponentSoundType *			Sound;
};

struct ComponentImplType
{
	struct ComponentBaseType			Base;		//< Base component type		
	uint32								Type;		//< Type of implementation component
	union ComponentAttributesType		Attributes;	//< Implementation components
};

static struct ComponentTagType
{
	char								Name[0x60];	//< Tag descriptor
} ComponentTags[COMPONENT_TYPE_SIZE] = {
	{ "Base" },
	{ "Transform" },
	{ "Collision" },
	{ "Animation" },
	{ "Physics" },
	{ "Render" },
	{ "Occlusion" },
	{ "Sound" }
};

struct ComponentDataType
{
	uint32								Type;		//< Component data type
	void *								Ptr;		//< Component data structure implementation
};

struct ComponentType
{
	struct EntityType *					Entity;		//< Entity which component is attached
	struct ComponentDataType			Data;		//< Component data
	struct ComponentImplType			Impl;		//< Component implementation
	char *								Tag;		//< Component type tag
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize a base component
////////////////////////////////////////////////////////////
#define ComponentInitializeBase(Component, Create, Destroy) \
	 do { \
		Component->Impl.Base.Create = Create; \
		Component->Impl.Base.Destroy = Destroy; \
	 } while (0)

#define ComponentTypeBase(Component) \
	((Type *)((&Component->Impl.Attributes) - OffsetOf(struct ComponentImplType, Attributes)))

#define ComponentTypeImpl(Component, Type) ((Type *)(&Component->Impl.Attributes))

#define ComponentDataImpl(Component, BaseType, DataType) ((DataType *)(&((BaseType *)Component->Data)->Impl[0]))

////////////////////////////////////////////////////////////
/// Create a component
////////////////////////////////////////////////////////////
struct ComponentType * ComponentCreate(struct EntityData * Entity, struct ComponentImplType * Impl, struct ComponentDataType * Data);

////////////////////////////////////////////////////////////
/// Destroy a component
////////////////////////////////////////////////////////////
void ComponentDestroy(struct ComponentType * Component);

#endif // WORLD_COMPONENT_H
