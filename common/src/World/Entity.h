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

#ifndef WORLD_ENTITY_H
#define WORLD_ENTITY_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Math/Geometry/Bounding/Box.h>
#include <Math/Geometry/Bounding/Sphere.h>
#include <Math/Geometry/Matrix.h>
#include <Math/Geometry/Vector.h>
#include <Math/Geometry/Quaternion.h>

#include <World/Build.h>
#include <World/Terrain.h>
#include <World/Trigger.h>
#include <World/Model.h>
#include <World/Light.h>
#include <World/Particle.h>
#include <World/Point.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define ENTITY_TERRAIN			0x00
#define ENTITY_TRIGGER			0x01
#define ENTITY_MODEL			0x02
#define ENTITY_LIGHT			0x03
#define ENTITY_PARTICLE			0x04
#define ENTITY_POINT			0x05

////////////////////////////////////////////////////////////
// Data structure
////////////////////////////////////////////////////////////
struct EntityType
{
	uint32						Index;

	// 
	struct Quaternion			Orientation;
	struct Quaternion			Rotation;
	struct Vector3f				Scale;

	// Collision
	struct BoundingBox *		Box;
	struct BoundingSphere *		ViewArea;
    
	// Representation
	struct Matrix4f				WorldMatrix;

	struct Vector3f				Right;
    struct Vector3f				Up;
    struct Vector3f				Forward;
    
	// Physics
    struct Vector3f				Position;
    struct Vector3f				Velocity;
	struct Vector3f				Acceleration;
	struct Vector3f				Force;
	float						Mass;

    struct Vector3f				EulerOrient;
    struct Vector3f				EulerRotate;
    
    bool						ConstrainedToWorldYAxis;

	union
	{
		struct TerrainType *	Terrain;
		struct TriggerType *	Trigger;
		struct ModelType *		Model;
		struct LightType *		Light;
		struct ParticleGroup *	Particle;
		struct PointType *		Point;
	} Attr;

	uint32 Type;
};

////////////////////////////////////////////////////////////
// Entity includes
////////////////////////////////////////////////////////////
#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
#	include <World/EntityRender.h>
#endif

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create an entity
////////////////////////////////////////////////////////////
struct EntityType * EntityCreate(uint32 Type);

////////////////////////////////////////////////////////////
/// Destroy an entity
////////////////////////////////////////////////////////////
void EntityDestroy(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Set velocity of the entity
////////////////////////////////////////////////////////////
void EntitySetVelocity(struct EntityType * Entity, float x, float y, float z);

////////////////////////////////////////////////////////////
/// Set position of the entity
////////////////////////////////////////////////////////////
void EntitySetPosition(struct EntityType * Entity, float x, float y, float z);

////////////////////////////////////////////////////////////
/// Changes the direction the entity is facing. This directly
/// affects the orientation of the entity's right, up, and forward vectors.
/// This is usually called in response to the user's input if the entity
/// is able to be moved by the user.
////////////////////////////////////////////////////////////
void EntityOrient(struct EntityType * Entity, float Heading, float Pitch, float Roll);

////////////////////////////////////////////////////////////
/// EntityRotate does not change the direction the entity is facing. This method
/// allows the entity to deallocately spin around without affecting its orientation
/// and its right, up, and forward vectors. For example, if this entity is
/// a planet, then EntityRotate is used to spin the planet on its y axis. If this
/// entity is an asteroid, then EntityRotate() is used to tumble the asteroid as
/// it moves in space.
////////////////////////////////////////////////////////////
void EntityRotate(struct EntityType * Entity, float Heading, float Pitch, float Roll);

////////////////////////////////////////////////////////////
/// Set scale vector of entity
////////////////////////////////////////////////////////////
void EntityScale(struct EntityType * Entity, float x, float y, float z);

////////////////////////////////////////////////////////////
/// Compute right, up and forward vectors
////////////////////////////////////////////////////////////
void EntityExtractAxes(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Update entity position
////////////////////////////////////////////////////////////
void EntityUpdatePosition(struct EntityType * Entity, struct Vector3f * EulerRotateElapsed, struct Vector3f * Heading, float ElapsedTime);

////////////////////////////////////////////////////////////
/// Update entity rotation
////////////////////////////////////////////////////////////
void EntityUpdateRotation(struct EntityType * Entity, struct Vector3f * EulerRotateElapsed, struct Vector3f * Heading);

////////////////////////////////////////////////////////////
/// Update an entity
////////////////////////////////////////////////////////////
void EntityUpdate(struct EntityType * Entity, float ElapsedTime);

#endif // WORLD_ENTITY_H
