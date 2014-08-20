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

#ifndef WORLD_LIGHT_H
#define WORLD_LIGHT_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>
#include <World/Build.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define LIGHT_TYPE_SPOT			0x00
#define LIGHT_TYPE_POINT		0x01

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct LightType
{
	uinteger	Id;			//< Refers to LightManager
	uinteger	Type;		//< Type of light
	bool		Enabled;	//< If light is enabled or not
};

////////////////////////////////////////////////////////////
// Member data access macros
////////////////////////////////////////////////////////////
#define EntityLight(Entity) Entity->Attr.Light

#define EntityLightRender(Entity) (struct LightRenderType *) \
								  (((uint8*)EntityLight(Entity)) + sizeof(struct struct LightType))

////////////////////////////////////////////////////////////
// Entity includes
////////////////////////////////////////////////////////////
#include <World/Entity.h>

////////////////////////////////////////////////////////////
// Light includes
////////////////////////////////////////////////////////////
#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
#	include <World/LightRender.h>
#endif

////////////////////////////////////////////////////////////
/// Create a light entity
////////////////////////////////////////////////////////////
struct EntityType * LightCreate(uinteger Id, uinteger Type);

////////////////////////////////////////////////////////////
/// Update a light entity
////////////////////////////////////////////////////////////
void LightUpdate(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Enable or disable a light entity
////////////////////////////////////////////////////////////
void LightModify(struct EntityType * Entity, bool Enable);

////////////////////////////////////////////////////////////
/// Destroy a light entity
////////////////////////////////////////////////////////////
void LightDestroy(struct EntityType * Entity);

#endif // WORLD_LIGHT_H
