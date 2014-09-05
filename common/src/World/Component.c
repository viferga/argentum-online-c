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
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create a component
////////////////////////////////////////////////////////////
struct ComponentType * ComponentCreate(uint32 Type, struct EntityData * Entity, void * Data)
{
	struct ComponentType * Component = (struct ComponentType *)MemoryAllocate(sizeof(struct ComponentType));

	if (Component)
	{
		Component->Type = Type;
		Component->Type = Entity;
		Component->Data = Data;

		ComponentInitializeBase(Component, NULL, NULL);

		if (Type != COMPONENT_TYPE_BASE)
		{
			Component->Interface.Attributes = (union ComponentImplType *)MemoryAllocate(sizeof(union ComponentImplType));
		}
		else
		{
			Component->Interface.Attributes = NULL;
		}

		return Component;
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
		if (Component->Interface.Attributes)
		{
			MemoryDeallocate(Component->Interface.Attributes);
		}

		MemoryDeallocate(Component);
	}
}