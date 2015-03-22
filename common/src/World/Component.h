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
#include <Math/Geometry/Bounding/Box.h>
#include <Math/Geometry/Bounding/Sphere.h>
#include <Math/Geometry/Bounding/Frustum.h>
#include <Math/Geometry/Matrix.h>
#include <Math/Geometry/Vector.h>
#include <Math/Geometry/Quaternion.h>

#include <World/Build.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define COMPONENT_DATA_LENGTH_DEFAULT			0x00

#define COMPONENT_DATA_BASE						0x00
#define COMPONENT_DATA_TRANSFORM				0x01
#define COMPONENT_DATA_COLLISION				0x02
#define COMPONENT_DATA_COLLISION_BOX			0x03
#define COMPONENT_DATA_COLLISION_SPHERE			0x04
#define COMPONENT_DATA_COLLISION_FRUSTUM		0x05
#define COMPONENT_DATA_ANIMATION				0x06
#define COMPONENT_DATA_PHYSICS					0x07
#define COMPONENT_DATA_RENDER					0x08
#define COMPONENT_DATA_OCCLUSION				0x09
#define COMPONENT_DATA_SOUND					0x0A

#define COMPONENT_DATA_SIZE						0x0B

#define COMPONENT_TYPE_COLLISION_IMPL_BOX		0x00
#define COMPONENT_TYPE_COLLISION_IMPL_SPHERE	0x01
#define COMPONENT_TYPE_COLLISION_IMPL_FRUSTUM	0x02

#define COMPONENT_TYPE_COLLISION_IMPL_SIZE		0x03

#define ComponentTypeGetImpl(DataType)			DataType - COMPONENT_DATA_COLLISION - 1

static struct ComponentDataTypeInfo					//< Map between component data type id and its type id
{
	uint32								Type;		//< Type associated to data component
} ComponentDataInfoType[COMPONENT_DATA_SIZE];

#define COMPONENT_TYPE_BASE						0x00
#define COMPONENT_TYPE_TRANSFORM				0x01
#define COMPONENT_TYPE_COLLISION				0x02
#define COMPONENT_TYPE_ANIMATION				0x03
#define COMPONENT_TYPE_PHYSICS					0x04
#define COMPONENT_TYPE_RENDER					0x05
#define COMPONENT_TYPE_OCCLUSION				0x06
#define COMPONENT_TYPE_SOUND					0x07

#define COMPONENT_TYPE_SIZE						0x08

static struct ComponentTagType						//< Map between component type and its tag
{
	char								Name[0x60];	//< Tag descriptor
} ComponentTags[COMPONENT_TYPE_SIZE];

typedef struct ComponentTypesImplElement
{
	const struct ComponentImplType *	Impl;		//< Component type implementation
} ComponentTypesImpl[COMPONENT_DATA_SIZE];

static ComponentTypesImpl ComponentTypesDefault;	//< Table of component types by default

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
///	declared as base, for components that are basic, and dont
///	have derivation.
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

struct ComponentCollisionType
{
	//< Update collision data of an entity
	void (*Update)(struct EntityType * Entity, float ElapsedTime);

	//< Check if collides with another component
	bool (*Collide)(struct ComponentType * Collider, struct ComponentType * Target);

	struct ComponentCollisionVisitorType
	{
		//< Check if collides with another component
		bool (*Collide[COMPONENT_TYPE_COLLISION_IMPL_SIZE])(struct ComponentType * Collider, struct ComponentCollisionData * Target);
	} Impl;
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
	void (*Velocity)(struct EntityType * Entity, struct Vector3f * Velocity);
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
	void (*Origin)(struct EntityType * Entity, struct Vector3f * Position);
};

union ComponentAttributesType
{
	struct ComponentBaseType *			Base;		//< Pointer to parent component type (in case of base type only)
	struct ComponentTransformType *		Transform;	//< Transform component type
	struct ComponentCollisionType *		Collision;	//< Collision component type
	struct ComponentAnimationType *		Animation;	//< Animation component type
	struct ComponentPhysicsType *		Physics;	//< Physics component type
	struct ComponentRenderType *		Render;		//< Render component type
	struct ComponentOcclusionType *		Occlusion;	//< Occlusion component type
	struct ComponentSoundType *			Sound;		//< Sound component type
};

////////////////////////////////////////////////////////////
/// Component data implementation structure
////////////////////////////////////////////////////////////
struct ComponentImplData
{
	uint32								Type;		//< Component type id
	uint32								Size;		//< Component data size
	union ComponentAttributesData *		Attributes;	//< Implementation components
};

////////////////////////////////////////////////////////////
/// Component type implementation structure
////////////////////////////////////////////////////////////
struct ComponentImplType
{
	struct ComponentBaseType			Base;		//< Base component type
	uint32								Type;		//< Component type id
	union ComponentAttributesType		Attributes;	//< Implementation components
};

////////////////////////////////////////////////////////////
/// Component implementation structure
////////////////////////////////////////////////////////////
struct ComponentType
{
	ComponentIdType						Index;		//< Index if need in managed way
	struct EntityType *					Entity;		//< Entity which component is attached
	struct ComponentImplData			DataImpl;	//< Component data implementation
	const struct ComponentImplType *	TypeImpl;	//< Component type implementation
	char *								Tag;		//< Component type tag
	bool								Managed;	//< Check if data is managed externally or not
};

////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Size macro definition for static definitions
////////////////////////////////////////////////////////////
#define ComponentSize(DataType, DerivedSize) \
	(sizeof(struct ComponentType) + ComponentDataSize[DataType] + DerivedSize)

////////////////////////////////////////////////////////////
/// Obtains the implementation component
////////////////////////////////////////////////////////////
#define ComponentTypeDecl(Name)				struct Component ## Name ## Type

#define ComponentTypeImpl(Component, Name)	((ComponentTypeDecl(Name) *)((Component)->TypeImpl->Attributes.Name))

////////////////////////////////////////////////////////////
/// Obtains the base component data
////////////////////////////////////////////////////////////
#define ComponentDataImplBase(Component, DataType) ((DataType *)((Component)->DataImpl.Attributes))

////////////////////////////////////////////////////////////
/// Obtains the pointer to the data implementation
////////////////////////////////////////////////////////////
#define ComponentGetDataImpl(Component) (union ComponentAttributesData *) (((uint8 *)(Component)) + sizeof(struct ComponentType))

////////////////////////////////////////////////////////////
/// Obtains the derived component data (contiguous allocation)
////////////////////////////////////////////////////////////
#define ComponentDataImplDerived(Component, BaseDataType, DerivedDataType) \
	((DerivedDataType *)(&(ComponentDataImplBase(Component, BaseDataType)->Impl[0])))

////////////////////////////////////////////////////////////
/// Declare easy access for component type implementations
////////////////////////////////////////////////////////////
#define ComponentTypeImplDecl(Component, Name)		ComponentTypeImpl(Component, Name)

#	define ComponentTypeBase(Component)				ComponentTypeImplDecl(Component, Base)
#	define ComponentTypeTransform(Component)		ComponentTypeImplDecl(Component, Transform)
#	define ComponentTypeCollision(Component)		ComponentTypeImplDecl(Component, Collision)
#	define ComponentTypeAnimation(Component)		ComponentTypeImplDecl(Component, Animation)
#	define ComponentTypePhysics(Component)			ComponentTypeImplDecl(Component, Physics)
#	define ComponentTypeRender(Component)			ComponentTypeImplDecl(Component, Render)
#	define ComponentTypeOcclusion(Component)		ComponentTypeImplDecl(Component, Occlusion)

////////////////////////////////////////////////////////////
/// Declare easy access for component data interfaces
///
///	By default, size of interfaces (pure virtual) are 1 byte,
///	the size of inheritable components, if there is no
///	derived data equals to (sizeof(ParentComponentDataType) - 1)
///	if derived data (sizeof(ParentComponentDataType) + 
///	sizeof(DerivedComponentDataType) - 1)
///
///	Usage {
///
///	// With generic base component :
///
///	#define ComponentDataBaseTerrain(Component)	\
///		(struct ComponentBaseTerrainData *) \
///			ComponentDataBase(Component)
///
///	struct ComponentBaseTerrainData * TerrainBaseData =
///		ComponentDataBaseTerrain(Component);
///
///	// With a normal component (not inheritable) :
///
///	struct ComponentTransformData * TransformData =
///		ComponentDataTransform(Component);
///
///	// With a pure virtual component (it can be casted,
///	//  accessed directly or by using implementation macros) :
///
///	struct ComponentCollisionBoxData * CollisionBoxData = 
///		(struct ComponentCollisionData *)
///		ComponentDataCollision(Component); // cast
///
///	struct ComponentCollisionBoxData * CollisionBoxData =
///		(struct ComponentCollisionData *) // optional cast (derivation)
///		Component->DataImpl.Attributes->Collision; // direct access
///
///	struct ComponentCollisionBoxData * CollisionBoxData =
///		ComponentDataCollisionBox(Component); // macro
///
///	// Mix (component inheritance) :
///	//
///	//	+---------+		 +-------------------+
///	//	| Physics | <--- | PhysicsKinematics |
///	//	+---------+		 +-------------------+
///
///	#define ComponentDataPhysicsKinematics(Component) ComponentDataImplDecl(Component, Physics, Kinematics)
///
///	// Same component (memory is contiguous) but different inherit attributes :
///	
///	struct ComponentPhysicsData * KinematicsBaseData = ComponentDataPhysics(Component);
///	struct ComponentPhysicsKinematicsData * KinematicsData = ComponentDataPhysicsKinematics(Component);
///
/// }
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Declare easy access for component data
////////////////////////////////////////////////////////////
#define ComponentDataTypeDecl(Name)					struct Component ## Name ## Data

#define ComponentDataDecl(Component, Name)			ComponentDataImplBase(Component, ComponentDataTypeDecl(Name))

//#	define ComponentDataBase(Component)				ComponentDataDecl(Component, Base)
//#	define ComponentDataBase(Component, Derived)	ComponentDataImplDerived((Component), struct ComponentBaseData, Derived)
#	define ComponentDataBase(Component, Derived)	(Derived *)ComponentGetDataImpl(Component)
#	define ComponentDataTransform(Component)		ComponentDataDecl(Component, Transform)
#	define ComponentDataCollision(Component)		ComponentDataDecl(Component, Collision)
#	define ComponentDataAnimation(Component)		ComponentDataDecl(Component, Animation)
#	define ComponentDataPhysics(Component)			ComponentDataDecl(Component, Physics)
//#	define ComponentDataRender(Component, Derived)	ComponentDataImplDerived((Component), struct ComponentRenderData, Derived)
#	define ComponentDataRender(Component, Derived)	(Derived *)ComponentGetDataImpl(Component)
#	define ComponentDataSound(Component)			ComponentDataDecl(Component, Sound)

////////////////////////////////////////////////////////////
/// Declare easy access for component data implementations
////////////////////////////////////////////////////////////
#define ComponentDerivedDataTypeDecl(Name, Derived)	struct Component ## Name ## Derived ## Data

#define ComponentDataImplDecl(Component, Name, Derived)	\
						ComponentDataImplDerived(	(Component), \
													ComponentDataTypeDecl(Name), \
													ComponentDerivedDataTypeDecl(Name, Derived) \
												)

#	define ComponentDataCollisionBox(Component)		ComponentDataImplDecl(Component, Collision, Box)
#	define ComponentDataCollisionSphere(Component)	ComponentDataImplDecl(Component, Collision, Sphere)
#	define ComponentDataCollisionFrustum(Component)	ComponentDataImplDecl(Component, Collision, Frustum)

/*
#define ComponentDerivedDataTypeDeclEntity(Name, EntityTypeName)	struct EntityTypeName ## Component ## Name ## Data

#define ComponentDataImplDeclEntity(Component, Name, EntityTypeName)	\
						ComponentDataImplDerivedEntity(	(Component), \
														ComponentDataTypeDecl(Name), \
														ComponentDerivedDataTypeDecl(Name, EntityTypeName) \
												)

#define ComponentDataBase(Component, EntityTypeName)	ComponentDataImplDecl(Component, Base, EntityTypeName)
*/

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create a component (optional with a given type impl)
///
///	If no [DataImpl] defined, the component is created
///	with no data attached to it.
///
///	If there is [DataImpl] defined, but not has allocated
///	data for implementation, data is preallocated automatically
///	with no support for derived data (review this, or just
///	adopt this constrait).
///
///	If [DataImpl] defined and allocation done (this means
///	that management will be done externally), then only
///	copy the pointer to allocated data. External allocation
///	and deallocation can also be done dynamically or statically.
///	In case of dynamically, component data must be
///	deallocated explicitly when calling to the component
///	data destructor. Otherwise it can be deallocated after
///	destruction of the component (by this way, deallocation
///	can be performed in block).
///
///
///	If no [TypeImpl] defined, the system will use the
///	predefined callbacks associated to the data.
///	Otherwise it will override the callbacks with the
///	new implementation.
///
///	Overridden functions can call parent functions if
///	needed, by using the same strategy as if [Type Impl]
///	was not defined.
////////////////////////////////////////////////////////////
struct ComponentType * ComponentCreate(	struct EntityType * Entity,
										struct ComponentImplData * DataImpl,
										struct ComponentImplType * TypeImpl);


////////////////////////////////////////////////////////////
/// Initialize a component previously created
////////////////////////////////////////////////////////////
struct ComponentType * ComponentInitialize(	struct ComponentType * Component,
											struct EntityType * Entity,
											struct ComponentImplData * DataImpl,
											struct ComponentImplType * TypeImpl);

////////////////////////////////////////////////////////////
/// Create type of component with data previously initialized
////////////////////////////////////////////////////////////
struct ComponentType * ComponentCreateType(	struct ComponentType * Component,
											struct EntityType * Entity,
											struct ComponentImplType * TypeImpl);

////////////////////////////////////////////////////////////
/// Get the size of a component including its data block
////////////////////////////////////////////////////////////
uint32 ComponentGetSize(uint32 DataType, uint32 DerivedSize);

////////////////////////////////////////////////////////////
/// Destroy a component
///
///	Deallocation of data can be done automatically, by
///	means of the destructor of the component (dynamically)
///	or after destruction of all components (statically).
////////////////////////////////////////////////////////////
void ComponentDestroy(struct ComponentType * Component);

#endif // WORLD_COMPONENT_H
