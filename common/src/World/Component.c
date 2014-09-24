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
	sizeof(struct ComponentBaseData),
	sizeof(struct ComponentTransformData),
	sizeof(struct ComponentCollisionData),
	sizeof(struct ComponentCollisionBoxData),
	sizeof(struct ComponentCollisionSphereData),
	sizeof(struct ComponentAnimationData),
	sizeof(struct ComponentPhysicsData),
	sizeof(struct ComponentRenderData),
	sizeof(struct ComponentOcclusionData),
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

	//
	if (DataImpl != NULL && DataImpl->Attributes == NULL)
	{

		ComponentDataSize[DataImpl->Type]



		/*
		// Copy the size of component
		if (DataImpl->Size > 0)
		{
			Component->DataImpl.Size = DataImpl->Size;
		}
		else
		{
			Component->DataImpl.Size = ComponentDataSize[DataImpl->Type];
		}

		// Otherwhise allocate it automatically by default
		Component->DataImpl.Attributes = (union ComponentAttributesData *)MemoryAllocate(
													Component->DataImpl.Size);

		// Deallocation done automatically
		Component->Managed = false;
		*/
	}
	else
	{
		Component = (struct ComponentType *)MemoryAllocate(sizeof(struct ComponentType));
	}

	if (Component)
	{
		if (DataImpl != NULL)
		{
			// Copy the data type
			Component->DataImpl.Type = DataImpl->Type;

			// Copy the size of component
			Component->DataImpl.Size = DataImpl->Size;

			// If there is a valid data input
			if (DataImpl->Attributes != NULL)
			{
				// Assign data to the entity
				Component->DataImpl.Attributes = DataImpl->Attributes;

				// Data deallocation will be done by manager
				Component->Managed = true;
			}
			else
			{
				// Copy the size of component
				if (DataImpl->Size > 0)
				{
					Component->DataImpl.Size = DataImpl->Size;
				}
				else
				{
					Component->DataImpl.Size = ComponentDataSize[DataImpl->Type];
				}

				// Otherwhise allocate it automatically by default
				Component->DataImpl.Attributes = (union ComponentAttributesData *)MemoryAllocate(
															Component->DataImpl.Size);

				// Deallocation done automatically
				Component->Managed = false;
			}
		}
		else
		{
			// Delegate creation of data object in the component create method
			Component->DataImpl.Type = COMPONENT_DATA_BASE;
			Component->DataImpl.Size = 0;
			Component->DataImpl.Attributes = NULL;

			// Data allocation/deallocation will be done by manager
			Component->Managed = true;
		}

		// Check if derived type implementation or not
		if (TypeImpl != NULL)
		{
			// Initialize as a derived type component
			Component->TypeImpl = TypeImpl;
		}
		else
		{
			// Initialize as a basic component
			Component->TypeImpl = ComponentTypes[ComponentDataInfoType[DataImpl->Type].Type].Impl;
		}

		// Check if implementation exists and for type safety
		if (Component->TypeImpl && Component->TypeImpl->Type == ComponentDataInfoType[DataImpl->Type].Type)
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

uinteger ComponentSize(struct ComponentType * Component)
{
	if (Component)
	{
		ComponentDataSize[Component->DataImpl.Type];
	}

	return 0;
}

////////////////////////////////////////////////////////////
/// Destroy a component
////////////////////////////////////////////////////////////
void ComponentDestroy(struct ComponentType * Component)
{
	if (Component)
	{
		if (Component->Entity)
		{
			// Destroy component
			Component->TypeImpl->Base.Destroy(Component->Entity);

			// Set impl reference
			Component->TypeImpl = NULL;

			// Set tag reference
			Component->Tag = NULL;

			// Detach from entity
			EntityDetachComponent(Component->Entity, Component);

			// If deallocation has not been managed
			if (Component->DataImpl.Attributes != NULL)
			{
				// If allocation was done automatically
				if (Component->Deallocate)
				{
					// Deallocate data automatically
					MemoryDeallocate(Component->DataImpl.Attributes);
				}
				else
				{
					// Deallocation done externally, set to null the reference
					Component->DataImpl.Attributes = NULL;
				}
			}
		}

		MemoryDeallocate(Component);
	}
}