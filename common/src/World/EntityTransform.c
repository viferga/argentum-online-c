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
	struct ComponentTransformData * Transform = ComponentDataTransform(EntityComponentTransform(Entity));
	
	if (Data != NULL)
	{
		struct ComponentTransformData * Parameters = (struct ComponentTransformData *)Data;

		Matrix4fCopy(&Transform->WorldMatrix, &Parameters->WorldMatrix);

		QuaternionCopy(&Transform->Orientation, &Parameters->Orientation);

		QuaternionCopy(&Transform->Rotation, &Parameters->Rotation);

		Vector3fCopy(&Transform->Scale, &Parameters->Scale);

		Vector3fCopy(&Transform->Right, &Parameters->Right);

		Vector3fCopy(&Transform->Up, &Parameters->Up);

		Vector3fCopy(&Transform->Forward, &Parameters->Forward);

		Vector3fCopy(&Transform->EulerOrient, &Parameters->EulerRotate);

		Transform->ConstrainedToWorldYAxis = Parameters->ConstrainedToWorldYAxis;
	}
	else
	{
		Matrix4fIdentity(&Transform->WorldMatrix);

		QuaternionIdentity(&Transform->Orientation);

		QuaternionIdentity(&Transform->Rotation);

		Vector3fSet(&Transform->Scale, 1.0f, 1.0f, 1.0f);

		Vector3fSet(&Transform->Right, 1.0f, 0.0f, 0.0f);

		Vector3fSet(&Transform->Up, 0.0f, 1.0f, 0.0f);

		Vector3fSet(&Transform->Forward, 0.0f, 0.0f, -1.0f);

		Vector3fSetNull(&Transform->Position);

		Vector3fSetNull(&Transform->EulerOrient);

		Vector3fSetNull(&Transform->EulerRotate);

		Transform->ConstrainedToWorldYAxis = false;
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
void EntityTransformPosition(struct EntityType * Entity, float x, float y, float z)
{
	struct ComponentTransformData * Transform = ComponentDataTransform(EntityComponentTransform(Entity));

	Vector3fSet(&Transform->Position, x, y, z);
}

////////////////////////////////////////////////////////////
/// Set direction of entity
////////////////////////////////////////////////////////////
void EntityTransformOrient(struct EntityType * Entity, float Heading, float Pitch, float Roll)
{
	struct ComponentTransformData * Transform = ComponentDataTransform(EntityComponentTransform(Entity));

	Vector3fIncrement(&Transform->EulerOrient, Pitch, Heading, Roll);
	
	FloatRound(Transform->EulerOrient.x);
	FloatRound(Transform->EulerOrient.y);
	FloatRound(Transform->EulerOrient.z);
}

////////////////////////////////////////////////////////////
/// Set rotation of entity
////////////////////////////////////////////////////////////
void EntityTransformRotate(struct EntityType * Entity, float Heading, float Pitch, float Roll)
{
	struct ComponentTransformData * Transform = ComponentDataTransform(EntityComponentTransform(Entity));

	Vector3fIncrement(&Transform->EulerRotate, Pitch, Heading, Roll);
	
	FloatRound(Transform->EulerRotate.x);
	FloatRound(Transform->EulerRotate.y);
	FloatRound(Transform->EulerRotate.z);
}

////////////////////////////////////////////////////////////
/// Set scale vector of entity
////////////////////////////////////////////////////////////
void EntityTransformScale(struct EntityType * Entity, float x, float y, float z)
{
	struct ComponentTransformData * Transform = ComponentDataTransform(EntityComponentTransform(Entity));

	Vector3fSet(&Transform->Scale, x, y, z);
}

////////////////////////////////////////////////////////////
/// Compute right, up and forward vectors
////////////////////////////////////////////////////////////
void EntityExtractAxes(struct EntityType * Entity)
{
	struct ComponentTransformData * Transform = ComponentDataTransform(EntityComponentTransform(Entity));
	struct Matrix4f Matrix;
	
	QuaternionToMatrix(&Transform->Orientation, &Matrix);

	Vector3fSet(&Transform->Right, Matrix.m[0][0], Matrix.m[0][1], Matrix.m[0][2]);
	Vector3fNormalize(&Transform->Right);

    Vector3fSet(&Transform->Up, Matrix.m[1][0], Matrix.m[1][1], Matrix.m[1][2]);
    Vector3fNormalize(&Transform->Up);

	Vector3fSet(&Transform->Forward, -Matrix.m[2][0], -Matrix.m[2][1], -Matrix.m[2][2]);
    Vector3fNormalize(&Transform->Forward);
}

////////////////////////////////////////////////////////////
/// Update entity position
////////////////////////////////////////////////////////////
void EntityUpdatePosition(struct EntityType * Entity, struct Vector3f * EulerRotateElapsed, struct Vector3f * Heading, float ElapsedTime)
{
	struct ComponentTransformData * Transform = ComponentDataTransform(EntityComponentTransform(Entity));
	struct ComponentPhysicsData * Physics = ComponentDataPhysics(EntityComponentPhysics(Entity));

    struct Vector3f VelocityElapsed, EulerOrientElapsed;
    struct Vector3f PreviousPosition;

	Vector3fMultiplyEx(&VelocityElapsed,	&Physics->Velocity,			ElapsedTime);
	Vector3fMultiplyEx(&EulerOrientElapsed,	&Transform->EulerOrient,	ElapsedTime);
	Vector3fMultiplyEx(EulerRotateElapsed,	&Transform->EulerRotate,	ElapsedTime);

    EntityExtractAxes(Entity);

	Vector3fCopy(&PreviousPosition, &Transform->Position);

	Vector3fIncrement(&Transform->Position,	Transform->Right.x * VelocityElapsed.x,
											Transform->Right.y * VelocityElapsed.x,
											Transform->Right.z * VelocityElapsed.x);

	Vector3fIncrement(&Transform->Position,	Transform->Up.x	* VelocityElapsed.y,
											Transform->Up.y * VelocityElapsed.y,
											Transform->Up.z	* VelocityElapsed.y);

	Vector3fIncrement(&Transform->Position,	Transform->Forward.x * VelocityElapsed.z,
											Transform->Forward.y * VelocityElapsed.z,
											Transform->Forward.z * VelocityElapsed.z);

	Vector3fSubtractEx(Heading, &Transform->Position, &PreviousPosition);

	Vector3fNormalize(Heading);
}

////////////////////////////////////////////////////////////
/// Update entity rotation
////////////////////////////////////////////////////////////
void EntityUpdateRotation(struct EntityType * Entity, struct Vector3f * EulerRotateElapsed, struct Vector3f * Heading)
{
	struct ComponentTransformData * Transform = ComponentDataTransform(EntityComponentTransform(Entity));
    struct Quaternion Quat;
	struct Matrix4f Matrix;

	QuaternionToMatrix(&Transform->Orientation, &Matrix);
	QuaternionFromEulerEx(&Quat, &Matrix, EulerRotateElapsed, Transform->ConstrainedToWorldYAxis);

    // When moving backwards invert rotations to match direction of travel
	if (Vector3fDot(Heading, &Transform->Forward) < 0.0f)
	{
		QuaternionInverse(&Quat);
	}

	QuaternionMultQuaternion(&Transform->Orientation, &Quat, &Transform->Orientation);
	QuaternionNormalize(&Transform->Orientation);

    // Update the entity's deallocate rotation
	QuaternionToMatrix(&Transform->Rotation, &Matrix);
	QuaternionFromEulerEx(&Quat, &Matrix, EulerRotateElapsed, Transform->ConstrainedToWorldYAxis);

	QuaternionMultQuaternion(&Transform->Rotation, &Quat, &Transform->Rotation);
	QuaternionNormalize(&Transform->Rotation);

    // Clear the entity's cached euler rotations for this frame
	Vector3fSetNull(&Transform->EulerOrient);
	Vector3fSetNull(&Transform->EulerRotate);

	// Clear velocity for this frame
	ComponentTypePhysics(EntityComponentTransform(Entity))->Velocity(Entity, 0.0f, 0.0f, 0.0f);
}

////////////////////////////////////////////////////////////
/// Set world matrix of the entity
////////////////////////////////////////////////////////////
void EntityTransformWorldMatrix(struct EntityType * Entity, struct Matrix4f * WorldMatrix)
{
	struct ComponentTransformData * Transform = ComponentDataTransform(EntityComponentTransform(Entity));

	Matrix4fCopy(&Transform->WorldMatrix, WorldMatrix);

	QuaternionFromMatrix(&Transform->Orientation, WorldMatrix);

	Vector3fSet(&Transform->Position, WorldMatrix->m[3][0], WorldMatrix->m[3][1], WorldMatrix->m[3][2]);

    EntityExtractAxes(Entity);
}


////////////////////////////////////////////////////////////
/// Update entity world matrix
////////////////////////////////////////////////////////////
void EntityUpdateWorldMatrix(struct EntityType * Entity)
{
	struct ComponentTransformData * Transform = ComponentDataTransform(EntityComponentTransform(Entity));
    struct Quaternion Quat;

	QuaternionMultQuaternion(&Transform->Rotation, &Transform->Orientation, &Quat);
	
	QuaternionNormalize(&Quat);

	QuaternionToMatrix(&Quat, &Transform->WorldMatrix);

    Transform->WorldMatrix.m[3][0] = Transform->Position.x;
    Transform->WorldMatrix.m[3][1] = Transform->Position.y;
    Transform->WorldMatrix.m[3][2] = Transform->Position.z;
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

