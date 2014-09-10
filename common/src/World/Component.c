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
#include <System/Memory/General.h>
#include <World/Component.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
static struct ComponentTypesImpl
{
	struct ComponentImplType *			Impl;		//< Component type implementation
} ComponentTypes[COMPONENT_TYPE_SIZE] = {
	{ &ComponentBaseImpl },							//< Base component type
	{ &ComponentTransformImpl },					//< Transform component type
	{ &ComponentCollisionImpl },					//< Generic collision component type
	{ &ComponentCollisionBoxImpl },					//< Bounding box component type
	{ &ComponentCollisionSphereImpl },				//< Bounding sphere component type
	{ &ComponentAnimationImpl },					//< Animation component type
	{ &ComponentPhysicsImpl },						//< Physics component type
	{ &ComponentRenderImpl },						//< Render component type
	{ &ComponentOcclusionImpl },					//< Occlusion component type
	{ &ComponentSoundImpl }							//< Sound component type
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create a component
////////////////////////////////////////////////////////////
struct ComponentType * ComponentCreate(struct EntityData * Entity, void * Data, uint32 DataType)
{
	struct ComponentType * Component = (struct ComponentType *)MemoryAllocate(sizeof(struct ComponentType));

	if (Component)
	{
		Component->Entity = Entity;
		Component->Data = Data;
		Component->DataType = DataType;

		Component->Impl = &ComponentTypes[ComponentDataInfoType[DataType].Type].Impl;

		if (Component->Impl && Component->Impl->Type == ComponentDataInfoType[DataType].Type)
		{
			Component->Tag = &ComponentTags[Component->Impl->Type].Name[0];

			// Attach to entity 
			if (Entity)
			{
				EntityAttachComponent(Entity, Component);
			}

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
		// Detach from entity
		if (Component->Entity)
		{
			EntityDetachComponent(Component->Entity, Component);
		}

		MemoryDeallocate(Component);
	}
}