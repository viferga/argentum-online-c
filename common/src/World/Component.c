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
#include <World/Component.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Map between component data type id and its type id
////////////////////////////////////////////////////////////
struct ComponentDataTypeInfo
	ComponentDataInfoType[COMPONENT_DATA_SIZE] = {
	
		{ COMPONENT_TYPE_BASE },					//< COMPONENT_DATA_BASE
		{ COMPONENT_TYPE_TRANSFORM },				//< COMPONENT_DATA_TRANSFORM
		{ COMPONENT_TYPE_COLLISION },				//< COMPONENT_DATA_COLLISION
		{ COMPONENT_TYPE_COLLISION },				//< COMPONENT_DATA_COLLISION_BOX
		{ COMPONENT_TYPE_COLLISION },				//< COMPONENT_DATA_COLLISION_SPHERE
		{ COMPONENT_TYPE_COLLISION },				//< COMPONENT_DATA_COLLISION_FRUSTUM
		{ COMPONENT_TYPE_ANIMATION },				//< COMPONENT_DATA_ANIMATION
		{ COMPONENT_TYPE_PHYSICS },					//< COMPONENT_DATA_PHYSICS
		{ COMPONENT_TYPE_RENDER },					//< COMPONENT_DATA_RENDER
		{ COMPONENT_TYPE_OCCLUSION },				//< COMPONENT_DATA_OCCLUSION
		{ COMPONENT_TYPE_SOUND }					//< COMPONENT_DATA_SOUND
};

////////////////////////////////////////////////////////////
/// Array holding size of each component data
////////////////////////////////////////////////////////////
static uinteger ComponentDataSize[COMPONENT_DATA_SIZE] = {
	sizeof(struct ComponentBaseData) - 1,
	sizeof(struct ComponentTransformData),
	sizeof(struct ComponentCollisionData) - 1,
	sizeof(struct ComponentCollisionBoxData),
	sizeof(struct ComponentCollisionSphereData),
	sizeof(struct ComponentCollisionFrustumData),
	sizeof(struct ComponentAnimationData) - 1,
	sizeof(struct ComponentPhysicsData) - 1,
	sizeof(struct ComponentRenderData) - 1,
	sizeof(struct ComponentOcclusionData) - 1,
	sizeof(struct ComponentSoundData)
};


////////////////////////////////////////////////////////////
/// Map between component type and its tag
////////////////////////////////////////////////////////////
struct ComponentTagType
	ComponentTags[COMPONENT_TYPE_SIZE] = {

		{ "Base" },									//< COMPONENT_TYPE_BASE
		{ "Transform" },							//< COMPONENT_TYPE_TRANSFORM
		{ "Collision" },							//< COMPONENT_TYPE_COLLISION
		{ "Animation" },							//< COMPONENT_TYPE_ANIMATION
		{ "Physics" },								//< COMPONENT_TYPE_PHYSICS
		{ "Render" },								//< COMPONENT_TYPE_RENDER
		{ "Occlusion" },							//< COMPONENT_DATA_OCCLUSION
		{ "Sound" }									//< COMPONENT_DATA_SOUND
};

////////////////////////////////////////////////////////////
/// Definition of interface base (null type implementation)
////////////////////////////////////////////////////////////
struct ComponentImplType ComponentBaseImpl = {
	ExprInit(Base, TypeInit(Create, NULL), TypeInit(Destroy, NULL)),
	TypeInit(Type, COMPONENT_TYPE_COLLISION),
	UnionInit(Attributes, Base, &(ComponentBaseImpl.Base))
};

////////////////////////////////////////////////////////////
/// Table of component types
////////////////////////////////////////////////////////////
struct ComponentTypesImpl
	ComponentTypes[COMPONENT_DATA_SIZE] = {

		{ &ComponentBaseImpl },						//< Base component type
		{ &ComponentTransformImpl },				//< Transform component type
		{ &ComponentCollisionImpl },				//< Generic collision component type
		{ &ComponentCollisionBoxImpl },				//< Bounding box component type
		{ &ComponentCollisionSphereImpl },			//< Bounding sphere component type
		{ NULL },									//< Bounding frustum has not component type implementation
		{ /*&ComponentAnimationImpl*/ NULL },		//< Animation component type
		{ &ComponentPhysicsImpl },					//< Physics component type
		{ /*&ComponentRenderImpl*/ NULL },			//< Render component type
		{ /*&ComponentOcclusionImpl*/ NULL },		//< Occlusion component type
		{ /*&ComponentSoundImpl*/ NULL }			//< Sound component type
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create a component
////////////////////////////////////////////////////////////
struct ComponentType * ComponentCreate(	struct EntityType * Entity,
										struct ComponentImplData * DataImpl,
										struct ComponentImplType * TypeImpl)
{
	struct ComponentType * Component = NULL;

	// Create component by its data
	if (DataImpl != NULL)
	{
		// If not attribute defined (automatically managed)
		if (DataImpl->Attributes == NULL)
		{
			// Calculate the size of component (component size, data type size, derived data size)
			uint32 Size = ComponentGetSize(DataImpl->Type, DataImpl->Size);

			// Allocate it automatically by default
			Component = (struct ComponentType *)MemoryAllocate(Size);

			if (Component)
			{
				// Copy the data type
				Component->DataImpl.Type = DataImpl->Type;

				// Set the attributes
				Component->DataImpl.Attributes = (union ComponentAttributesData *)
												((&Component) + sizeof(struct ComponentType));

				// Deallocation done automatically
				Component->Managed = false;
			}
		}
		else
		{
			Component = (struct ComponentType *)MemoryAllocate(sizeof(struct ComponentType));

			if (Component)
			{
				// Copy the data type
				Component->DataImpl.Type = DataImpl->Type;

				// Copy the size of component
				Component->DataImpl.Size = DataImpl->Size;

				// Assign data to the entity
				Component->DataImpl.Attributes = DataImpl->Attributes;

				// Data deallocation will be done by manager
				Component->Managed = true;
			}
		}
	}
	else
	{
		Component = (struct ComponentType *)MemoryAllocate(sizeof(struct ComponentType));

		if (Component)
		{
			// Delegate creation of data object in the component create method
			Component->DataImpl.Type = COMPONENT_DATA_BASE;
			Component->DataImpl.Size = 0;
			Component->DataImpl.Attributes = NULL;

			// Data allocation / deallocation will be done by manager
			Component->Managed = true;
		}
	}

	// Define the type, tag and attach to entity
	if (Component)
	{
		// Check if derived type implementation or not
		if (TypeImpl != NULL)
		{
			// Initialize as a derived type component
			Component->TypeImpl = TypeImpl;
		}
		else
		{
			// Initialize as a basic component
			Component->TypeImpl = ComponentTypes[ComponentDataInfoType[Component->DataImpl.Type].Type].Impl;
		}

		// Check if implementation exists and for type safety
		if (Component->TypeImpl && Component->TypeImpl->Type == ComponentDataInfoType[Component->DataImpl.Type].Type)
		{
			// Initialize tag data
			Component->Tag = &ComponentTags[Component->TypeImpl->Type].Name[0];

			// Attach component to the entity
			if (Entity)
			{
				EntityAttachComponent(Entity, Component);
			}

			// Initialize component
			Component->TypeImpl->Base.Create(Entity);

			return Component;
		}
		else
		{
			MemoryDeallocate(Component);
		}
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Get the size of a component including its data block
////////////////////////////////////////////////////////////
uint32 ComponentGetSize(uint32 DataType, uint32 DerivedSize)
{
	return sizeof(struct ComponentType) + ComponentDataSize[DataType] + DerivedSize;
}

////////////////////////////////////////////////////////////
/// Destroy a component
////////////////////////////////////////////////////////////
void ComponentDestroy(struct ComponentType * Component)
{
	if (Component)
	{
		// Detach from entity
		if (Component->Entity)
		{
			// Destroy component
			Component->TypeImpl->Base.Destroy(Component->Entity);

			// Detach from entity
			EntityDetachComponent(Component->Entity, Component);
		}

		// Set tag reference
		Component->Tag = NULL;

		// Set impl reference
		Component->TypeImpl = NULL;

		// Set data attributes reference
		Component->DataImpl.Attributes = NULL;

		// Deallocate data automatically
		MemoryDeallocate(Component);
	}
}