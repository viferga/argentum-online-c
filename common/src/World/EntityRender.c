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
#include <Graphics/Device.h>
#include <World/EntityRender.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Set world matrix of the entity
////////////////////////////////////////////////////////////
void EntitySetWorldMatrix(struct EntityType * Entity, struct Matrix4f * WorldMatrix)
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
/// Render an entity
////////////////////////////////////////////////////////////
void EntityRender(struct EntityType * Entity)
{
	// Load entity world matrix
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
			/*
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
			*/

			//ModelRender(Entity);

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
