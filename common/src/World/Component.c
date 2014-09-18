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
struct ComponentType * ComponentCreate(struct EntityType * Entity, void * Data, uint32 DataType, struct ComponentImplType * Impl)
{
	struct ComponentType * Component = (struct ComponentType *)MemoryAllocate(sizeof(struct ComponentType));

	if (Component)
	{
		// Initialize data (must be always preallocated)
		Component->Data = Data;

		// Initialize component data type
		Component->DataType = DataType;

		// Check if derived implementation or not
		if (Impl != NULL)
		{
			// Initialize as a derived component
			Component->Impl = Impl;
		}
		else
		{
			// Initialize as a basic component
			Component->Impl = ComponentTypes[ComponentDataInfoType[DataType].Type].Impl;
		}

		// Check if implementation exists and for type safety
		if (Component->Impl && Component->Impl->Type == ComponentDataInfoType[DataType].Type)
		{
			// Initialize tag data
			Component->Tag = &ComponentTags[Component->Impl->Type].Name[0];

			// Attach component to the entity
			if (Entity)
			{
				EntityAttachComponent(Entity, Component);
			}

			// Initialize component
			Component->Impl->Base.Create(Entity, Data);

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
/// Destroy a component
////////////////////////////////////////////////////////////
void ComponentDestroy(struct ComponentType * Component)
{
	if (Component)
	{	
		if (Component->Entity)
		{
			// Destroy component
			Component->Impl->Base.Destroy(Component->Entity);

			// Detach from entity
			EntityDetachComponent(Component->Entity, Component);
		}

		MemoryDeallocate(Component);
	}
}