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
#include <World/Entity.h>
#include <World/EntityTransform.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
const struct ComponentTransformType ComponentTransformAttr = {
	TypeInit(Update, &EntityTransformUpdate),
	TypeInit(Move, &EntityTransformPosition),
	TypeInit(Scale, &EntityTransformScale),
	TypeInit(Orient, &EntityTransformOrient),
	TypeInit(Rotate, &EntityTransformRotate),
	TypeInit(Matrix, &EntityTransformWorldMatrix)
};

const struct ComponentImplType ComponentTransformImpl = {
	ExprInit(Base, TypeInit(Create, &EntityTransformCreate), TypeInit(Destroy, &EntityTransformDestroy)),
	TypeInit(Type, COMPONENT_TYPE_TRANSFORM),
	UnionInit(Attributes, Transform, &ComponentTransformAttr)
};

#define FloatAngleRoundUp(Float) (Float > 360.0f ? Float -= 360.0f : 0)
#define FloatAngleRoundDown(Float) (Float < -360.0f ? Float += 360.0f : 0)
#define FloatAngleRound(Float) FloatAngleRoundUp(Float) && FloatAngleRoundDown(Float)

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
///
///	In this case allocation will be done managed
////////////////////////////////////////////////////////////
struct EntityType * EntityTransformCreate(struct EntityType * Entity)
{
	struct ComponentType * Transform = EntityComponentTransform(Entity);
	struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);
	
	if (TransformData != NULL)
	{
		Matrix4fIdentity(&TransformData->WorldMatrix);

		QuaternionIdentity(&TransformData->Orientation);

		QuaternionIdentity(&TransformData->Rotation);

		Vector3fSet(&TransformData->Scale, 1.0f, 1.0f, 1.0f);

		Vector3fSet(&TransformData->Right, 1.0f, 0.0f, 0.0f);

		Vector3fSet(&TransformData->Up, 0.0f, 1.0f, 0.0f);

		Vector3fSet(&TransformData->Forward, 0.0f, 0.0f, -1.0f);

		Vector3fSetNull(&TransformData->Position);

		Vector3fSetNull(&TransformData->EulerOrient);

		Vector3fSetNull(&TransformData->EulerRotate);

		TransformData->ConstrainedToWorldYAxis = true;
	}

	return Entity;
}

////////////////////////////////////////////////////////////
/// Destroy a transform component of an entity
////////////////////////////////////////////////////////////
void EntityTransformDestroy(struct EntityType * Entity)
{
	// Nothing to destroy in transform component
}

////////////////////////////////////////////////////////////
/// Set position of the entity
////////////////////////////////////////////////////////////
void EntityTransformPosition(struct EntityType * Entity, struct Vector3f * Position)
{
	struct ComponentType * Transform = EntityComponentTransform(Entity);
	struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

	Vector3fCopy(&TransformData->Position, Position);
}

////////////////////////////////////////////////////////////
/// Set direction of entity
////////////////////////////////////////////////////////////
void EntityTransformOrient(struct EntityType * Entity, struct Vector3f * Orientation)
{
	struct ComponentType * Transform = EntityComponentTransform(Entity);
	struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

	Vector3fAdd(&TransformData->EulerOrient, Orientation);
	
	FloatAngleRound(TransformData->EulerOrient.x);
	FloatAngleRound(TransformData->EulerOrient.y);
	FloatAngleRound(TransformData->EulerOrient.z);
}

////////////////////////////////////////////////////////////
/// Set rotation of entity
////////////////////////////////////////////////////////////
void EntityTransformRotate(struct EntityType * Entity, struct Vector3f * Rotation)
{
	struct ComponentType * Transform = EntityComponentTransform(Entity);
	struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

	Vector3fAdd(&TransformData->EulerRotate, Rotation);
	
	FloatAngleRound(TransformData->EulerRotate.x);
	FloatAngleRound(TransformData->EulerRotate.y);
	FloatAngleRound(TransformData->EulerRotate.z);
}

////////////////////////////////////////////////////////////
/// Set scale vector of entity
////////////////////////////////////////////////////////////
void EntityTransformScale(struct EntityType * Entity, struct Vector3f * Scale)
{
	struct ComponentType * Transform = EntityComponentTransform(Entity);
	struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

	Vector3fCopy(&TransformData->Scale, Scale);
}

////////////////////////////////////////////////////////////
/// Compute right, up and forward vectors
////////////////////////////////////////////////////////////
void EntityExtractAxes(struct EntityType * Entity)
{
	struct ComponentType * Transform = EntityComponentTransform(Entity);
	struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

	struct Matrix4f Matrix;
	
	QuaternionToMatrix(&TransformData->Orientation, &Matrix);

	Vector3fSet(&TransformData->Right, Matrix.m[0][0], Matrix.m[0][1], Matrix.m[0][2]);
	Vector3fNormalize(&TransformData->Right);

	Vector3fSet(&TransformData->Up, Matrix.m[1][0], Matrix.m[1][1], Matrix.m[1][2]);
	Vector3fNormalize(&TransformData->Up);

	Vector3fSet(&TransformData->Forward, -Matrix.m[2][0], -Matrix.m[2][1], -Matrix.m[2][2]);
	Vector3fNormalize(&TransformData->Forward);
}

////////////////////////////////////////////////////////////
/// Update entity position
////////////////////////////////////////////////////////////
void EntityUpdatePosition(struct EntityType * Entity, struct Vector3f * EulerRotateElapsed, struct Vector3f * Heading, float ElapsedTime)
{
	struct ComponentType * Transform = EntityComponentTransform(Entity);
	struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

	struct ComponentType * Physics = EntityComponentPhysics(Entity);
	struct ComponentPhysicsData * PhysicsData = ComponentDataPhysics(Physics);

    struct Vector3f VelocityElapsed, EulerOrientElapsed;
    struct Vector3f PreviousPosition;

	Vector3fMultiplyEx(&VelocityElapsed,	&PhysicsData->Velocity,			ElapsedTime);
	Vector3fMultiplyEx(&EulerOrientElapsed, &TransformData->EulerOrient, ElapsedTime);
	Vector3fMultiplyEx(EulerRotateElapsed, &TransformData->EulerRotate, ElapsedTime);

    EntityExtractAxes(Entity);

	Vector3fCopy(&PreviousPosition, &TransformData->Position);

	Vector3fIncrement(&TransformData->Position, TransformData->Right.x * VelocityElapsed.x,
											TransformData->Right.y * VelocityElapsed.x,
											TransformData->Right.z * VelocityElapsed.x);

	Vector3fIncrement(&TransformData->Position, TransformData->Up.x	* VelocityElapsed.y,
											TransformData->Up.y * VelocityElapsed.y,
											TransformData->Up.z	* VelocityElapsed.y);

	Vector3fIncrement(&TransformData->Position, TransformData->Forward.x * VelocityElapsed.z,
											TransformData->Forward.y * VelocityElapsed.z,
											TransformData->Forward.z * VelocityElapsed.z);

	Vector3fSubtractEx(Heading, &TransformData->Position, &PreviousPosition);

	Vector3fNormalize(Heading);
}

////////////////////////////////////////////////////////////
/// Update entity rotation
////////////////////////////////////////////////////////////
void EntityUpdateRotation(struct EntityType * Entity, struct Vector3f * EulerRotateElapsed, struct Vector3f * Heading)
{
	struct ComponentType * Transform = EntityComponentTransform(Entity);
	struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

	struct ComponentType * Physics = EntityComponentPhysics(Entity);
	struct ComponentPhysicsType * PhysicsType = ComponentTypePhysics(Physics);

	struct Quaternion Quat;
	struct Matrix4f Matrix;

	QuaternionToMatrix(&TransformData->Orientation, &Matrix);
	QuaternionFromEulerEx(&Quat, &Matrix, EulerRotateElapsed, TransformData->ConstrainedToWorldYAxis);

    // When moving backwards invert rotations to match direction of travel
	if (Vector3fDot(Heading, &TransformData->Forward) < 0.0f)
	{
		QuaternionInverse(&Quat);
	}

	QuaternionMultQuaternion(&TransformData->Orientation, &Quat, &TransformData->Orientation);
	QuaternionNormalize(&TransformData->Orientation);

    // Update the entity's deallocate rotation
	QuaternionToMatrix(&TransformData->Rotation, &Matrix);
	QuaternionFromEulerEx(&Quat, &Matrix, EulerRotateElapsed, TransformData->ConstrainedToWorldYAxis);

	QuaternionMultQuaternion(&TransformData->Rotation, &Quat, &TransformData->Rotation);
	QuaternionNormalize(&TransformData->Rotation);

    // Clear the entity's cached euler rotations for this frame
	Vector3fSetNull(&TransformData->EulerOrient);
	Vector3fSetNull(&TransformData->EulerRotate);

	// Clear velocity for this frame
	PhysicsType->Velocity(Entity, &Vector3fNull);
}

////////////////////////////////////////////////////////////
/// Set world matrix of the entity
////////////////////////////////////////////////////////////
void EntityTransformWorldMatrix(struct EntityType * Entity, struct Matrix4f * WorldMatrix)
{
	struct ComponentType * Transform = EntityComponentTransform(Entity);
	struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

	Matrix4fCopy(&TransformData->WorldMatrix, WorldMatrix);

	QuaternionFromMatrix(&TransformData->Orientation, WorldMatrix);

	Vector3fSet(&TransformData->Position, WorldMatrix->m[3][0], WorldMatrix->m[3][1], WorldMatrix->m[3][2]);

    EntityExtractAxes(Entity);
}


////////////////////////////////////////////////////////////
/// Update entity world matrix
////////////////////////////////////////////////////////////
void EntityUpdateWorldMatrix(struct EntityType * Entity)
{
	struct ComponentType * Transform = EntityComponentTransform(Entity);
	struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

    struct Quaternion Quat;

	QuaternionMultQuaternion(&TransformData->Rotation, &TransformData->Orientation, &Quat);
	
	QuaternionNormalize(&Quat);

	QuaternionToMatrix(&Quat, &TransformData->WorldMatrix);

	TransformData->WorldMatrix.m[3][0] = TransformData->Position.x;
	TransformData->WorldMatrix.m[3][1] = TransformData->Position.y;
	TransformData->WorldMatrix.m[3][2] = TransformData->Position.z;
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

