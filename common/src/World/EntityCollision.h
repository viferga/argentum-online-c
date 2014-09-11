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

#ifndef WORLD_ENTITY_COLLISION_H
#define WORLD_ENTITY_COLLISION_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <World/Component.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

// ...

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////

//< Generic collision type definition
static struct ComponentCollisionType ComponentCollisionAttr = {
	TypeInit(Update, NULL),
	TypeInit(Collide, NULL)
};

static struct ComponentImplType ComponentCollisionImpl = {
	ExprInit(Base, TypeInit(Create, NULL), TypeInit(Destroy, NULL)),
	TypeInit(Type, COMPONENT_TYPE_COLLISION),
	UnionInit(Attributes, Collision, &ComponentCollisionAttr)
};

//< Bounding box collision type definition
static struct ComponentCollisionType ComponentCollisionBoxAttr = {
	TypeInit(Update, &EntityCollisionBoxUpdate),
	TypeInit(Collide, &EntityCollisionBoxCollide)
};

static struct ComponentImplType ComponentCollisionBoxImpl = {
	ExprInit(Base, TypeInit(Create, &EntityCollisionBoxCreate), TypeInit(Destroy, &EntityCollisionBoxDestroy)),
	TypeInit(Type, COMPONENT_TYPE_COLLISION),
	UnionInit(Attributes, Collision, &ComponentCollisionBoxAttr)
};

//< Bounding sphere collision type definition
static struct ComponentCollisionType ComponentCollisionSphereAttr = {
	TypeInit(Update, &EntityCollisionSphereUpdate),
	TypeInit(Collide, &EntityCollisionSphereCollide)
};

static struct ComponentImplType ComponentCollisionSphereImpl = {
	ExprInit(Base, TypeInit(Create, &EntityCollisionSphereCreate), TypeInit(Destroy, &EntityCollisionSphereDestroy)),
	TypeInit(Type, COMPONENT_TYPE_COLLISION),
	UnionInit(Attributes, Collision, &ComponentCollisionSphereAttr)
};

#endif // WORLD_ENTITY_COLLISION_H
