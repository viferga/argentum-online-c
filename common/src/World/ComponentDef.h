////////////////////////////////////////////////////////////////////////////////////////////////////////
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

#ifndef WORLD_COMPONENT_DEFINITIONS_H
#define WORLD_COMPONENT_DEFINITIONS_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Bounding/Box.h>
#include <Math/Geometry/Bounding/Sphere.h>
#include <Math/Geometry/Bounding/Frustum.h>
#include <Math/Geometry/Matrix.h>
#include <Math/Geometry/Vector.h>
#include <Math/Geometry/Quaternion.h>

#include <World/Build.h>

#include <Preprocessor/If.h>
#include <Preprocessor/For.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define COMPONENT_DATA_LENGTH_DEFAULT				0x00
#define COMPONENT_DATA_MASK_EMPTY					UINTEGER_MIN_RANGE

#define COMPONENT_DATA_BASE							0x00
#define COMPONENT_DATA_TRANSFORM					0x01
#define COMPONENT_DATA_COLLISION					0x02
#define COMPONENT_DATA_COLLISION_BOX				0x03
#define COMPONENT_DATA_COLLISION_SPHERE				0x04
#define COMPONENT_DATA_COLLISION_FRUSTUM			0x05
#define COMPONENT_DATA_ANIMATION					0x06
#define COMPONENT_DATA_PHYSICS						0x07
#define COMPONENT_DATA_RENDER						0x08
#define COMPONENT_DATA_OCCLUSION					0x09
#define COMPONENT_DATA_SOUND						0x0A

#define COMPONENT_DATA_SIZE							0x0B

#define COMPONENT_TYPE_COLLISION_IMPL_BOX			0x00
#define COMPONENT_TYPE_COLLISION_IMPL_SPHERE		0x01
#define COMPONENT_TYPE_COLLISION_IMPL_FRUSTUM		0x02

#define COMPONENT_TYPE_COLLISION_IMPL_SIZE			0x03

#define ComponentCollisionTypeGetImpl(DataType)		DataType - COMPONENT_DATA_COLLISION - 1

static struct ComponentDataTypeInfo					//< Map between component data type id and its type id
{
	uint32								Type;		//< Type associated to data component
} ComponentDataInfoType[COMPONENT_DATA_SIZE];

#define COMPONENT_TYPE_BASE							0x00
#define COMPONENT_TYPE_TRANSFORM					0x01
#define COMPONENT_TYPE_COLLISION					0x02
#define COMPONENT_TYPE_ANIMATION					0x03
#define COMPONENT_TYPE_PHYSICS						0x04
#define COMPONENT_TYPE_RENDER						0x05
#define COMPONENT_TYPE_OCCLUSION					0x06
#define COMPONENT_TYPE_SOUND						0x07

#define COMPONENT_TYPE_SIZE							0x08

static struct ComponentTagType						//< Map between component type and its tag
{
	char								Name[0x60];	//< Tag descriptor
} ComponentTags[COMPONENT_TYPE_SIZE];

typedef struct ComponentTypesImplElement
{
	const struct ComponentImplType * (*Impl)();		//< Component type implementation
} ComponentTypesImpl[COMPONENT_DATA_SIZE];

#define COMPONENT_ID_INVALID	0xFFFFFFFF			//< Component invalid id for holding free ids in the table

typedef uint32					ComponentIdType;	//< Component id type for indexing

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Component data implementations and interfaces
///
///	The [Impl] attribute is used to make the derivation of
///	components, so by this way a component can be derivded
///	although it is being treated as if was of the same type
///	as parent.
///
///	[Impl] is the first byte of the derived structure (that
///	is allocated contigously in memory if there), so by this
///	way we can define three kinds of components:
///
///	1) Basic component, with no derivation (it doesn't have
///		the attribute [Impl] so it cannot be derived).
///
///	2) Pure interface, with no base implementation (it only
///		has a one attributed that is [Impl], this is just
///		a wrapper to make explicit that the component is of
///		that type).
///
///	3) Derived component, with base implementation (the base
///		component and the derived component have different
///		attributes, so we can access to base attributes o to
///		derived attributes, just casting the structure or
///		doing the OffsetOf trick if we want to access from
///		derived to the base).
////////////////////////////////////////////////////////////
struct ComponentBaseData
{
	uint8						Impl[1];			//< Base data if need that can be derived
};

struct ComponentTransformData
{
	struct Vector3f				Position;
	struct Quaternion			Rotation;
	struct Quaternion			Orientation;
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
	// todo: implement a callback for oncollide passing the list of entities ?
};

struct ComponentCollisionBoxData
{
	struct BoundingBox			Box;
};

struct ComponentCollisionSphereData
{
	struct BoundingSphere 		Sphere;
};

struct ComponentCollisionFrustumData
{
	struct FrustumType			Frustum;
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
	// uint8					Impl[1]; // Still not allowed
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
	char						Path[0xFF];
};

union ComponentAttributesData
{
	struct ComponentBaseData *			Base;		//< Base component data interface
	struct ComponentTransformData *		Transform;	//< Transform component data
	struct ComponentCollisionData *		Collision;	//< Collision component data interface
	struct ComponentAnimationData *		Animation;	//< Animation component data interface
	struct ComponentPhysicsData *		Physics;	//< Physics component data
	struct ComponentRenderData *		Render;		//< Render component data interface
	struct ComponentOcclusionData *		Occlusion;	//< Occlusion component data interface
	struct ComponentSoundData *			Sound;		//< Sound component data
};

////////////////////////////////////////////////////////////
// Entity forward declaration
////////////////////////////////////////////////////////////
struct EntityType;

////////////////////////////////////////////////////////////
/// Component type interfaces (callbacks or handlers)
///
///	These are the function virtual types. There are some
///	declared as base, for components that are basic, and
///	don't have derivation.
///
///	In case of derived components, these functions can be
///	override just passing a new type implementation.
////////////////////////////////////////////////////////////
struct ComponentBaseType
{
	//< Creates entity with component attached to it
	struct EntityType * (*Create)(struct EntityType * Entity);

	//< Destroy a component of an entity
	void (*Destroy)(struct EntityType * Entity);
};

struct ComponentTransformType
{
	//< Update transform component data of an entity
	void (*Update)(struct EntityType * Entity, float ElapsedTime);

	//< Change position of a component
	void (*Move)(struct EntityType * Entity, struct Vector3f * Position);

	//< Change scale of a component
	void (*Scale)(struct EntityType * Entity, struct Vector3f * Scale);

	//< Change orientation of a component (heading, pitch, roll)
	void (*Orient)(struct EntityType * Entity, struct Vector3f * Orientation);

	//< Change rotation of a component (heading, pitch, roll)
	void (*Rotate)(struct EntityType * Entity, struct Vector3f * Rotation);

	//< Modify world matrix of a component
	void (*Matrix)(struct EntityType * Entity, struct Matrix4f * WorldMatrix);
};

struct ComponentCollisionBoxType
{
	//< Set the data of a bounding box
	void (*SetBounds)(struct EntityType * Entity, struct Vector3f * Min, struct Vector3f * Max);

	//< Set the data of a bounding box by its center and radius
	void (*SetRadius)(struct EntityType * Entity, struct Vector3f * Center, float Radius);

	//< Create a bounding box from a list of vertices
	void (*Generate)(struct EntityType * Entity, struct Vector3f * VertList, uinteger Size);
};

struct ComponentCollisionSphereType
{
	//< Set the data of a bounding sphere
	void (*SetBounds)(struct EntityType * Entity, struct Vector3f * Center, float Radius);

	//< Set the radius of a bounding sphere
	void (*SetRadius)(struct EntityType * Entity, float Radius);

	//< Set the center of a bounding sphere
	void (*SetCenter)(struct EntityType * Entity, struct Vector3f * Center);
};

struct ComponentCollisionFrustumType
{
	//< Update frustum using a view projection matrix
	void (*Update)(struct EntityType * Entity, struct Matrix4f * ViewProj, float Depth);

	//< Update frustum using a view projection matrix extended
	void (*UpdateProjection)(struct EntityType * Entity, struct Matrix4f * View, struct Matrix4f * Proj, struct Matrix4f * ViewProj, float Depth);
};

struct ComponentCollisionType
{
	//< Check if collides with another component
	bool (*Collide)(struct ComponentType * Collider, struct ComponentType * Target);

	//< Double dispatch for holding methods over primitives
	struct ComponentCollisionDoubleDispatchType
	{
		//< Check if collides with another component (double dispatch pattern)
		bool (*Collide[COMPONENT_TYPE_COLLISION_IMPL_SIZE])(struct ComponentType * Collider, struct ComponentCollisionData * Target);
	} DispatchImpl;

	//< Type implementation (primitives and derived tables)
	union ComponentCollisionTypeImpl
	{
		const struct ComponentCollisionBoxType *		Box;
		const struct ComponentCollisionSphereType *		Sphere;
		const struct ComponentCollisionFrustumType *	Frustum;
		const void *									Derived;
	} TypeImpl;
};

struct ComponentAnimationType
{
	//< Updates animation component data
	void (*Animate)(struct EntityType * Entity, float ElapsedTime);
};

struct ComponentPhysicsType
{
	//< Set mass of the an entity
	void (*Mass)(struct EntityType * Entity, float Mass);

	//< Simulate physics of an entity
	void (*Generate)(struct EntityType * Entity, float ElapsedTime);

	//< Change velocity
	void (*Velocity)(struct EntityType * Entity, struct Vector3f * Velocity);
};

struct ComponentRenderType
{
	//< Draw an entity
	void (*Draw)(struct EntityType * Entity);

	//< Derived type implementation
	const void * TypeImpl;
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

	//< Set loop property of sound component
	void (*Loop)(struct EntityType * Entity, bool Loop);

	//< Set origin of sound component
	void (*Origin)(struct EntityType * Entity, struct Vector3f * Position);
};

union ComponentAttributesType
{
    const void *							(*Derived)();	//< Custom type implementation for extending the component virtual table
	const struct ComponentBaseType *		(*Base)();		//< Pointer to parent component type (in case of base type only)
	const struct ComponentTransformType *	(*Transform)();	//< Transform component type
	const struct ComponentCollisionType *	(*Collision)();	//< Collision component type
	const struct ComponentAnimationType *	(*Animation)();	//< Animation component type
	const struct ComponentPhysicsType *		(*Physics)();	//< Physics component type
	const struct ComponentRenderType *		(*Render)();	//< Render component type
	const struct ComponentOcclusionType *	(*Occlusion)();	//< Occlusion component type
	const struct ComponentSoundType *		(*Sound)();		//< Sound component type
};

////////////////////////////////////////////////////////////
/// Component data implementation structure
////////////////////////////////////////////////////////////
struct ComponentImplData
{
	uinteger							Type;		//< Component type id
	uinteger							Size;		//< Component data size
    union ComponentAttributesData *		Attributes;	//< Implementation components
};

////////////////////////////////////////////////////////////
/// Component type implementation structure
////////////////////////////////////////////////////////////
struct ComponentImplType
{
	struct ComponentBaseType			Base;		//< Base component type
	uinteger							Type;		//< Component type id
	union ComponentAttributesType		Attributes;	//< Implementation components
};

#endif // WORLD_COMPONENT_DEFINITIONS_H
