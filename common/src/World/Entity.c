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
#include <World/Entity.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////
#if 0
////////////////////////////////////////////////////////////
/// Create an entity
////////////////////////////////////////////////////////////
struct EntityType * EntityCreate(uint32 Type)
{
	struct EntityType * Entity = (struct EntityType*)MemoryAllocate(sizeof(struct EntityType));

	if (Entity == NULL)
		return NULL;

	Entity->Box = BoundingBoxCreate();

	Entity->ViewArea = BoundingSphereCreate();

	Matrix4fIdentity(&Entity->WorldMatrix);
	
	QuaternionIdentity(&Entity->Orientation);
	
	QuaternionIdentity(&Entity->Rotation);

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

	switch (Entity->Type)
	{
		case ENTITY_TERRAIN :
		{
			Entity->Attr.Terrain = TerrainCreate();
			break;
		}

		case ENTITY_TRIGGER :
		{
			Entity->Attr.Trigger = TriggerCreate();
			break;
		}

		case ENTITY_MODEL :
		{
			Entity->Attr.Model = ModelCreate();
			break;
		}

		case ENTITY_LIGHT :
		{
			Entity->Attr.Light = LightCreate();
			break;
		}

		case ENTITY_PARTICLE :
		{
			Entity->Attr.Particle = ParticleCreate();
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

////////////////////////////////////////////////////////////
/// Destroy an entity
////////////////////////////////////////////////////////////
void EntityDestroy(struct EntityType * Entity)
{
	BoundingBoxDestroy(Entity->Box);

	BoundingSphereDestroy(Entity->ViewArea);

	switch (Entity->Type)
	{
		case ENTITY_TERRAIN :
		{
			TerrainDestroy(Entity);
			break;
		}

		case ENTITY_TRIGGER :
		{
			TriggerDestroy(Entity);
			break;
		}

		case ENTITY_MODEL :
		{
			ModelDestroy(Entity);
			break;
		}

		case ENTITY_LIGHT :
		{
			LightDestroy(Entity);
			break;
		}

		case ENTITY_PARTICLE :
		{
			ParticleDestroy(Entity);
			break;
		}

		case ENTITY_POINT :
		{
			PointDestroy(Entity);
			break;
		}
	}

	MemoryDeallocate(Entity);
}
#endif
