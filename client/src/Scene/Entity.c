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
#include <Scene/Entity.h>
#include <Graphics/Device.h> //todo: remove this
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

void EntityExtractAxes(struct EntityType * Entity)
{
	struct Matrix4f Matrix;
	QuaternionToMatrix(&Entity->Orientation, &Matrix);

	Vector3fSet(&Entity->Right, Matrix.m[0][0], Matrix.m[0][1], Matrix.m[0][2]);
	Vector3fNormalize(&Entity->Right);

    Vector3fSet(&Entity->Up, Matrix.m[1][0], Matrix.m[1][1], Matrix.m[1][2]);
    Vector3fNormalize(&Entity->Up);

	Vector3fSet(&Entity->Forward, -Matrix.m[2][0], -Matrix.m[2][1], -Matrix.m[2][2]);
    Vector3fNormalize(&Entity->Forward);
}

struct EntityType * EntityCreate(uint32 Type)
{
	struct EntityType * Entity = (struct EntityType*)MemoryAllocate(sizeof(struct EntityType));

	if (Entity == NULL)
		return NULL;

	Matrix4fIdentity(&Entity->WorldMatrix);
	QuaternionIdentity(&Entity->Orientation);
	QuaternionIdentity(&Entity->Rotation);
	//Vector3fSet(&Entity->OffsetRotation, 0.0f, 0.0f, 0.0f);
	Vector3fSet(&Entity->Scale, 1.0f, 1.0f, 1.0f);

	Vector3fSet(&Entity->Right, 1.0f, 0.0f, 0.0f);
	Vector3fSet(&Entity->Up, 0.0f, 1.0f, 0.0f);
	Vector3fSet(&Entity->Forward, 0.0f, 0.0f, -1.0f);

	Vector3fSetNull(&Entity->Position);
	Vector3fSetNull(&Entity->Velocity);
	Vector3fSetNull(&Entity->EulerOrient);
	Vector3fSetNull(&Entity->EulerRotate);

    Entity->ConstrainedToWorldYAxis = false;

	Entity->Type = Type;

	Entity->Box = BoundingBoxCreate();

	switch (Entity->Type)
	{
		case ENTITY_TERRAIN :
		{
			EntityScale(Entity, 2.0f, 2.0f, 2.0f);
			Entity->Attr.Terrain = TerrainCreate();
			break;
		}

		case ENTITY_TRIGGER :
		{
			//TriggerCreate(Entity->Attr.Trigger);
			break;
		}

		case ENTITY_MODEL :
		{
			EntityRotate(Entity, 0.0f, 135.0f, 0.0f);
			EntityScale(Entity, 0.5f, 0.5f, 0.5f);

			Entity->Attr.Model = ModelCreate();
			break;
		}

		case ENTITY_LIGHT :
		{
			//LightCreate(Entity->Attr.Light);
			break;
		}

		case ENTITY_PARTICLE :
		{
			//ParticleCreate(Entity->Attr.Particle);
			break;
		}

		case ENTITY_POINT :
		{
			Entity->Attr.Point = PointCreate(POINT_SIZE_DEFAULT, NULL);
			break;
		}
	}

	return Entity;
}

void EntityDestroy(struct EntityType * Entity)
{
	BoundingBoxDestroy(Entity->Box);

	switch (Entity->Type)
	{
		case ENTITY_TERRAIN :
		{
			TerrainDestroy(Entity->Attr.Terrain);
			break;
		}

		case ENTITY_TRIGGER :
		{
			//TriggerDestroy(Entity->Attr.Trigger);
			break;
		}

		case ENTITY_MODEL :
		{
			ModelDestroy(Entity->Attr.Model);
			break;
		}

		case ENTITY_LIGHT :
		{
			//LightDestroy(Entity->Attr.Light);
			break;
		}

		case ENTITY_PARTICLE :
		{
			//ParticleDestroy(Entity->Attr.Particle);
			break;
		}

		case ENTITY_POINT :
		{
			PointDestroy(Entity->Attr.Point);
			break;
		}
	}

	MemoryDeallocate(Entity);
}

void EntitySetVelocity(struct EntityType * Entity, float x, float y, float z)
{
	Vector3fSet(&Entity->Velocity, x, y, z);
}

void EntitySetPosition(struct EntityType * Entity, float x, float y, float z)
{
	Vector3fSet(&Entity->Position, x, y, z);
}

void EntityOrient(struct EntityType * Entity, float Heading, float Pitch, float Roll)
{
    Entity->EulerOrient.x += Pitch;
    Entity->EulerOrient.y += Heading;
    Entity->EulerOrient.z += Roll;

    if (Entity->EulerOrient.x > 360.0f)
        Entity->EulerOrient.x -= 360.0f;

    if (Entity->EulerOrient.x < -360.0f)
        Entity->EulerOrient.x += 360.0f;

    if (Entity->EulerOrient.y > 360.0f)
        Entity->EulerOrient.y -= 360.0f;

    if (Entity->EulerOrient.y < -360.0f)
        Entity->EulerOrient.y += 360.0f;

    if (Entity->EulerOrient.z > 360.0f)
        Entity->EulerOrient.z -= 360.0f;

    if (Entity->EulerOrient.z < -360.0f)
        Entity->EulerOrient.z += 360.0f;
}

void EntityRotate(struct EntityType * Entity, float Heading, float Pitch, float Roll)
{
    Entity->EulerRotate.x += Pitch;
    Entity->EulerRotate.y += Heading;
    Entity->EulerRotate.z += Roll;

    if (Entity->EulerRotate.x > 360.0f)
        Entity->EulerRotate.x -= 360.0f;

    if (Entity->EulerRotate.x < -360.0f)
        Entity->EulerRotate.x += 360.0f;

    if (Entity->EulerRotate.y > 360.0f)
        Entity->EulerRotate.y -= 360.0f;

    if (Entity->EulerRotate.y < -360.0f)
        Entity->EulerRotate.y += 360.0f;

    if (Entity->EulerRotate.z > 360.0f)
        Entity->EulerRotate.z -= 360.0f;

    if (Entity->EulerRotate.z < -360.0f)
        Entity->EulerRotate.z += 360.0f;
}

void EntityScale(struct EntityType * Entity, float x, float y, float z)
{
	Vector3fSet(&Entity->Scale, x, y, z);
}

void EntitySetWorldMatrix(struct EntityType * Entity, struct Matrix4f * WorldMatrix)
{
	Matrix4fCopy(&Entity->WorldMatrix, WorldMatrix);

	QuaternionFromMatrix(&Entity->Orientation, WorldMatrix);

	Vector3fSet(&Entity->Position, WorldMatrix->m[3][0], WorldMatrix->m[3][1], WorldMatrix->m[3][2]);

    EntityExtractAxes(Entity);
}

void EntityUpdate(struct EntityType * Entity, float ElapsedTime)
{
    struct Vector3f VelocityElapsed, EulerOrientElapsed, EulerRotateElapsed;
    struct Vector3f OldPosition, Heading;
    struct Quaternion TempQuat;
	struct Matrix4f TempMatrix;

	QuaternionIdentity(&TempQuat);

	Vector3fMultiplyEx(&VelocityElapsed,	&Entity->Velocity,	  ElapsedTime);
	Vector3fMultiplyEx(&EulerOrientElapsed, &Entity->EulerOrient, ElapsedTime);
	Vector3fMultiplyEx(&EulerRotateElapsed, &Entity->EulerRotate, ElapsedTime);

    // Update the entity's position
    EntityExtractAxes(Entity);

	Vector3fCopy(&OldPosition, &Entity->Position);

	Vector3fIncrement(&Entity->Position, Entity->Right.x   * VelocityElapsed.x,
										 Entity->Right.y   * VelocityElapsed.x,
										 Entity->Right.z   * VelocityElapsed.x);
	Vector3fIncrement(&Entity->Position, Entity->Up.x	   * VelocityElapsed.y,
										 Entity->Up.y	   * VelocityElapsed.y,
										 Entity->Up.z	   * VelocityElapsed.y);
	Vector3fIncrement(&Entity->Position, Entity->Forward.x * VelocityElapsed.z,
										 Entity->Forward.y * VelocityElapsed.z,
										 Entity->Forward.z * VelocityElapsed.z);

	Vector3fSubtractEx(&Heading, &Entity->Position, &OldPosition);
	Vector3fNormalize(&Heading);

    // Update the entity's orientation
	QuaternionToMatrix(&Entity->Orientation, &TempMatrix);
	QuaternionFromEulerEx(&TempQuat, &TempMatrix, &EulerRotateElapsed, Entity->ConstrainedToWorldYAxis);

    // When moving backwards invert rotations to match direction of travel
	if (Vector3fDot(&Heading, &Entity->Forward) < 0.0f)
	{
		QuaternionInverse(&TempQuat);
	}

	QuaternionMultQuaternion(&Entity->Orientation, &TempQuat, &Entity->Orientation);
	QuaternionNormalize(&Entity->Orientation);

    // Update the entity's deallocate rotation
	QuaternionToMatrix(&Entity->Rotation, &TempMatrix);
	QuaternionFromEulerEx(&TempQuat, &TempMatrix, &EulerRotateElapsed, Entity->ConstrainedToWorldYAxis);

	QuaternionMultQuaternion(&Entity->Rotation, &TempQuat, &Entity->Rotation);
	QuaternionNormalize(&Entity->Rotation);

    // Update the entity's world matrix
	QuaternionMultQuaternion(&Entity->Rotation, &Entity->Orientation, &TempQuat);
	QuaternionNormalize(&TempQuat);

	QuaternionToMatrix(&TempQuat, &Entity->WorldMatrix);
    Entity->WorldMatrix.m[3][0] = Entity->Position.x;
    Entity->WorldMatrix.m[3][1] = Entity->Position.y;
    Entity->WorldMatrix.m[3][2] = Entity->Position.z;

    // Clear the entity's cached euler rotations and velocity for this frame
	Vector3fSetNull(&Entity->Velocity);
	Vector3fSetNull(&Entity->EulerOrient);
	Vector3fSetNull(&Entity->EulerRotate);

	// Update specific entity type
	switch (Entity->Type)
	{
		case ENTITY_TERRAIN :
		{
			#if 0 // by now
			TerrainUpdate(Entity->Attr.Terrain, ElapsedTime);
			#endif
			break;
		}

		case ENTITY_TRIGGER :
		{
			//TriggerUpdate(Entity->Attr.Trigger, &Entity->Position);
			break;
		}

		case ENTITY_MODEL :
		{
			ModelUpdate(Entity->Attr.Model, ElapsedTime);
			break;
		}

		case ENTITY_LIGHT :
		{
			//LightUpdate(Entity->Attr.Light, &Entity->Position);
			break;
		}

		case ENTITY_PARTICLE :
		{
			//ParticleUpdate(Entity->Attr.Particle, &Entity->Position);
			break;
		}

		case ENTITY_POINT :
		{
			PointUpdate(Entity->Attr.Point, ElapsedTime);
			break;
		}
	}
}

void EntityRender(struct EntityType * Entity)
{
	glPushMatrix();
	glLoadMatrixf(&Entity->WorldMatrix.m[0][0]);

	switch (Entity->Type)
	{
		case ENTITY_TERRAIN :
		{
			TerrainRender(Entity->Attr.Terrain);
			break;
		}

		case ENTITY_TRIGGER :
		{
			//TriggerRender(Entity->Attr.Trigger, &Entity->Position);
			break;
		}

		case ENTITY_MODEL :
		{
			//struct Matrix4f OffsetScale, OffsetTransform, OffsetOrient;

			//Matrix4fScaleVector(&OffsetScale, &Entity->Scale);
			//Matrix4fRotateVector(&OffsetRotation, &Entity->OffsetRotation);

			glPushAttrib(GL_CURRENT_BIT);
			glPushClientAttrib(GL_CLIENT_VERTEX_ARRAY_BIT);

			glEnableClientState(GL_VERTEX_ARRAY);
			glEnableClientState(GL_NORMAL_ARRAY);
			glEnableClientState(GL_TEXTURE_COORD_ARRAY);
			glDisableClientState(GL_COLOR_ARRAY);

			glPushMatrix();

			//glMultMatrixf(&OffsetScale.m[0][0]);
			//glMultMatrixf(&OffsetRotation.m[0][0]);

				glMatrixMode(GL_TEXTURE);
					DeviceExt()->glActiveTextureARB(GL_TEXTURE0_ARB);
						glPushMatrix();
							//Matrix4fTransformVector(&OffsetTransform, &Entity->Position);
							//Matrix4fRotateAngle(&OffsetOrient, Entity->Orientation.z, MATRIX_AXIS_Z);

							//glMultMatrixf(&OffsetTransform.m[0][0]);
							//glMultMatrixf(&OffsetRotation.m[0][0]);
							//glMultMatrixf(&OffsetOrient.m[0][0]);

							DeviceExt()->glActiveTextureARB(GL_TEXTURE1_ARB);

							glPushMatrix();
								//glMultMatrixf(&OffsetTransform.m[0][0]);
								//glMultMatrixf(&OffsetRotation.m[0][0]);
								//glMultMatrixf(&OffsetOrient.m[0][0]);

								ModelRender(Entity->Attr.Model);

							glPopMatrix();
					glPopMatrix();
				glMatrixMode(GL_MODELVIEW);

			glPopMatrix();

			glPopClientAttrib();
			glPopAttrib();
			break;
		}

		case ENTITY_LIGHT :
		{
			//LightRender(Entity->Attr.Light, &Entity->Position);
			break;
		}

		case ENTITY_PARTICLE :
		{
			//ParticleRender(Entity->Attr.Particle, &Entity->Position);
			break;
		}

		case ENTITY_POINT :
		{
			PointRender(Entity->Attr.Point);
			break;
		}
	}

	glPopMatrix();
}

