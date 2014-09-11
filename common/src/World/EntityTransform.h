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

#ifndef WORLD_ENTITY_TRANSFORM_H
#define WORLD_ENTITY_TRANSFORM_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <World/Component.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Set velocity of the entity
////////////////////////////////////////////////////////////
//void EntityPhysicsVelocity(struct EntityType * Entity, float x, float y, float z);

////////////////////////////////////////////////////////////
/// Create a transform component
////////////////////////////////////////////////////////////
struct EntityType * EntityTransformCreate(struct EntityType * Entity, void * Data);

////////////////////////////////////////////////////////////
/// Destroy a transform component of an entity
////////////////////////////////////////////////////////////
void EntityTransformDestroy(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Set position of the entity
////////////////////////////////////////////////////////////
void EntityTransformPosition(struct EntityType * Entity, float x, float y, float z);

////////////////////////////////////////////////////////////
/// Changes the direction the entity is facing. This directly
/// affects the orientation of the entity's right, up, and forward vectors.
/// This is usually called in response to the user's input if the entity
/// is able to be moved by the user.
////////////////////////////////////////////////////////////
void EntityTransformOrient(struct EntityType * Entity, float Heading, float Pitch, float Roll);

////////////////////////////////////////////////////////////
/// EntityRotate does not change the direction the entity is facing. This method
/// allows the entity to deallocately spin around without affecting its orientation
/// and its right, up, and forward vectors. For example, if this entity is
/// a planet, then EntityRotate is used to spin the planet on its y axis. If this
/// entity is an asteroid, then EntityRotate() is used to tumble the asteroid as
/// it moves in space.
////////////////////////////////////////////////////////////
void EntityTransformRotate(struct EntityType * Entity, float Heading, float Pitch, float Roll);

////////////////////////////////////////////////////////////
/// Set scale vector of entity
////////////////////////////////////////////////////////////
void EntityTransformScale(struct EntityType * Entity, float x, float y, float z);

////////////////////////////////////////////////////////////
/// Set world matrix of the entity
////////////////////////////////////////////////////////////
void EntityTransfromWorldMatrix(struct EntityType * Entity, struct Matrix4f * WorldMatrix);

////////////////////////////////////////////////////////////
/// Update an entity
////////////////////////////////////////////////////////////
void EntityTransformUpdate(struct EntityType * Entity, float ElapsedTime);

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
static struct ComponentTransformType ComponentTransformAttr = {
	TypeInit(Update, &EntityTransformUpdate),
	TypeInit(Move, &EntityTransformPosition),
	TypeInit(Scale, &EntityTransformScale),
	TypeInit(Orient, &EntityTransformOrient),
	TypeInit(Rotate, &EntityTransformRotate),
	TypeInit(Matrix, &EntityTransfromWorldMatrix)
};

static struct ComponentImplType ComponentTransformImpl = {
	ExprInit(Base, TypeInit(Create, &EntityTransformCreate), TypeInit(Destroy, &EntityTransformDestroy)),
	TypeInit(Type, COMPONENT_TYPE_TRANSFORM),
	UnionInit(Attributes, Transform, &ComponentTransformAttr)
};

#endif // WORLD_ENTITY_TRANSFORM_H
