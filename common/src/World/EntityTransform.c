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
#include <World/EntityTransform.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
struct ComponentTransformType ComponentTransformAttr = {
	TypeInit(Update, &EntityTransformUpdate),
	TypeInit(Move, &EntityTransformPosition),
	TypeInit(Scale, &EntityTransformScale),
	TypeInit(Orient, &EntityTransformOrient),
	TypeInit(Rotate, &EntityTransformRotate),
	TypeInit(Matrix, &EntityTransfromWorldMatrix)
};

struct ComponentImplType ComponentTransformImpl = {
	ExprInit(Base, TypeInit(Create, &EntityTransformCreate), TypeInit(Destroy, &EntityTransformDestroy)),
	TypeInit(Type, COMPONENT_TYPE_TRANSFORM),
	UnionInit(Attributes, Transform, &ComponentTransformAttr)
};

#define FloatRoundUp(Float) (Float > 360.0f ? Float -= 360.0f : 0)
#define FloatRoundDown(Float) (Float < -360.0f ? Float += 360.0f : 0)
#define FloatRound(Float) FloatRoundUp(Float) && FloatRoundDown(Float)

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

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
/// Update entity world matrix
////////////////////////////////////////////////////////////
void EntityUpdateWorldMatrix(struct EntityType * Entity);

////////////////////////////////////////////////////////////
/// Create a transform component
////////////////////////////////////////////////////////////
struct EntityType * EntityTransformCreate(struct EntityType * Entity, void * Data)
{
	struct ComponentType * TransformComponent = EntityComponentTransform(Entity);
	
	ComponentDataTransform(TransformComponent);

	// ..
}

////////////////////////////////////////////////////////////
/// Destroy a transform component of an entity
////////////////////////////////////////////////////////////
void EntityTransformDestroy(struct EntityType * Entity)
{

}

////////////////////////////////////////////////////////////
/// Set position of the entity
////////////////////////////////////////////////////////////
void EntityTransformPosition(struct EntityType * Entity, float x, float y, float z)
{
	struct ComponentType * TransformComponent = EntityComponentTransform(Entity);
	
	Vector3fSet(&ComponentDataTransform(TransformComponent)->Position, x, y, z);
}

////////////////////////////////////////////////////////////
/// Set direction of entity
////////////////////////////////////////////////////////////
void EntityTransformOrient(struct EntityType * Entity, float Heading, float Pitch, float Roll)
{
	struct ComponentType * TransformComponent = EntityComponentTransform(Entity);
	
	ComponentDataTransform(TransformComponent)->EulerOrient.x += Pitch;
    ComponentDataTransform(TransformComponent)->EulerOrient.y += Heading;
    ComponentDataTransform(TransformComponent)->EulerOrient.z += Roll;
	
	FloatRound(ComponentDataTransform(TransformComponent)->EulerOrient.x);
	FloatRound(ComponentDataTransform(TransformComponent)->EulerOrient.y);
	FloatRound(ComponentDataTransform(TransformComponent)->EulerOrient.z);
}

////////////////////////////////////////////////////////////
/// Set rotation of entity
////////////////////////////////////////////////////////////
void EntityTransformRotate(struct EntityType * Entity, float Heading, float Pitch, float Roll)
{
	struct ComponentType * TransformComponent = EntityComponentTransform(Entity);
	
	ComponentDataTransform(TransformComponent)->EulerRotate.x += Pitch;
    ComponentDataTransform(TransformComponent)->EulerRotate.y += Heading;
    ComponentDataTransform(TransformComponent)->EulerRotate.z += Roll;
	
	FloatRound(ComponentDataTransform(TransformComponent)->EulerRotate.x);
	FloatRound(ComponentDataTransform(TransformComponent)->EulerRotate.y);
	FloatRound(ComponentDataTransform(TransformComponent)->EulerRotate.z);
}

////////////////////////////////////////////////////////////
/// Set scale vector of entity
////////////////////////////////////////////////////////////
void EntityTransformScale(struct EntityType * Entity, float x, float y, float z)
{
	struct ComponentType * TransformComponent = EntityComponentTransform(Entity);
	
	Vector3fSet(&ComponentDataTransform(TransformComponent)->Scale, x, y, z);
}

////////////////////////////////////////////////////////////
/// Compute right, up and forward vectors
////////////////////////////////////////////////////////////
void EntityExtractAxes(struct EntityType * Entity)
{
	struct ComponentType * TransformComponent = EntityComponentTransform(Entity);
	struct Matrix4f Matrix;
	
	QuaternionToMatrix(&ComponentDataTransform(TransformComponent)->Orientation, &Matrix);

	Vector3fSet(&ComponentDataTransform(TransformComponent)->Right, Matrix.m[0][0], Matrix.m[0][1], Matrix.m[0][2]);
	Vector3fNormalize(&ComponentDataTransform(TransformComponent)->Right);

    Vector3fSet(&ComponentDataTransform(TransformComponent)->Up, Matrix.m[1][0], Matrix.m[1][1], Matrix.m[1][2]);
    Vector3fNormalize(&ComponentDataTransform(TransformComponent)->Up);

	Vector3fSet(&ComponentDataTransform(TransformComponent)->Forward, -Matrix.m[2][0], -Matrix.m[2][1], -Matrix.m[2][2]);
    Vector3fNormalize(&ComponentDataTransform(TransformComponent)->Forward);
}

////////////////////////////////////////////////////////////
/// Update entity position
////////////////////////////////////////////////////////////
void EntityUpdatePosition(struct EntityType * Entity, struct Vector3f * EulerRotateElapsed, struct Vector3f * Heading, float ElapsedTime)
{
    struct Vector3f VelocityElapsed, EulerOrientElapsed;
    struct Vector3f PreviousPosition;

	Vector3fMultiplyEx(&VelocityElapsed,	&Entity->Velocity,	  ElapsedTime);
	Vector3fMultiplyEx(&EulerOrientElapsed,	&Entity->EulerOrient, ElapsedTime);
	Vector3fMultiplyEx(EulerRotateElapsed,	&Entity->EulerRotate, ElapsedTime);

    EntityExtractAxes(Entity);

	Vector3fCopy(&PreviousPosition, &Entity->Position);

	Vector3fIncrement(&Entity->Position, Entity->Right.x   * VelocityElapsed.x,
										 Entity->Right.y   * VelocityElapsed.x,
										 Entity->Right.z   * VelocityElapsed.x);
	Vector3fIncrement(&Entity->Position, Entity->Up.x	   * VelocityElapsed.y,
										 Entity->Up.y	   * VelocityElapsed.y,
										 Entity->Up.z	   * VelocityElapsed.y);
	Vector3fIncrement(&Entity->Position, Entity->Forward.x * VelocityElapsed.z,
										 Entity->Forward.y * VelocityElapsed.z,
										 Entity->Forward.z * VelocityElapsed.z);

	Vector3fSubtractEx(Heading, &Entity->Position, &PreviousPosition);

	Vector3fNormalize(Heading);
}

////////////////////////////////////////////////////////////
/// Update entity rotation
////////////////////////////////////////////////////////////
void EntityUpdateRotation(struct EntityType * Entity, struct Vector3f * EulerRotateElapsed, struct Vector3f * Heading)
{
    struct Quaternion Quat;
	struct Matrix4f Matrix;

	QuaternionToMatrix(&Entity->Orientation, &Matrix);
	QuaternionFromEulerEx(&Quat, &Matrix, EulerRotateElapsed, Entity->ConstrainedToWorldYAxis);

    // When moving backwards invert rotations to match direction of travel
	if (Vector3fDot(Heading, &Entity->Forward) < 0.0f)
	{
		QuaternionInverse(&Quat);
	}

	QuaternionMultQuaternion(&Entity->Orientation, &Quat, &Entity->Orientation);
	QuaternionNormalize(&Entity->Orientation);

    // Update the entity's deallocate rotation
	QuaternionToMatrix(&Entity->Rotation, &Matrix);
	QuaternionFromEulerEx(&Quat, &Matrix, EulerRotateElapsed, Entity->ConstrainedToWorldYAxis);

	QuaternionMultQuaternion(&Entity->Rotation, &Quat, &Entity->Rotation);
	QuaternionNormalize(&Entity->Rotation);

    // Clear the entity's cached euler rotations and velocity for this frame
	Vector3fSetNull(&Entity->Velocity);
	Vector3fSetNull(&Entity->EulerOrient);
	Vector3fSetNull(&Entity->EulerRotate);
}

////////////////////////////////////////////////////////////
/// Set world matrix of the entity
////////////////////////////////////////////////////////////
void EntityTransformWorldMatrix(struct EntityType * Entity, struct Matrix4f * WorldMatrix)
{
	Matrix4fCopy(&Entity->WorldMatrix, WorldMatrix);

	QuaternionFromMatrix(&Entity->Orientation, WorldMatrix);

	Vector3fSet(&Entity->Position, WorldMatrix->m[3][0], WorldMatrix->m[3][1], WorldMatrix->m[3][2]);

    EntityExtractAxes(Entity);
}


////////////////////////////////////////////////////////////
/// Update entity world matrix
////////////////////////////////////////////////////////////
void EntityUpdateWorldMatrix(struct EntityType * Entity)
{
    struct Quaternion Quat;

	QuaternionMultQuaternion(&Entity->Rotation, &Entity->Orientation, &Quat);
	
	QuaternionNormalize(&Quat);

	QuaternionToMatrix(&Quat, &Entity->WorldMatrix);

    Entity->WorldMatrix.m[3][0] = Entity->Position.x;
    Entity->WorldMatrix.m[3][1] = Entity->Position.y;
    Entity->WorldMatrix.m[3][2] = Entity->Position.z;
}

////////////////////////////////////////////////////////////
/// Update transform of an entity
////////////////////////////////////////////////////////////
void EntityTransformUpdate(struct EntityType * Entity, float ElapsedTime)
{
	struct Vector3f EulerRotateElapsed, Heading;

	EntityUpdatePosition(Entity, &EulerRotateElapsed, &Heading, ElapsedTime);

	EntityUpdateRotation(Entity, &EulerRotateElapsed, &Heading);
}

