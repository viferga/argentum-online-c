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
#include <World/Point.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
struct EntityFactoryType EntityPointFactory = {
	ENTITY_TYPE_POINT,
	TypeInit(Create, &EntityPointCreate),
	TypeInit(Destroy, &EntityPointDestroy),
	TypeInit(InitializeImpl, &PointFactoryInitialize),
	TypeInit(DestroyImpl, &PointFactoryDestroy),
	NULL,
	NULL
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize component pool of point factory
////////////////////////////////////////////////////////////
bool PointFactoryInitialize()
{
	// Initialize transform components
	if (!EntityFactoryCreateComponents(&EntityPointFactory,
		COMPONENT_DATA_TRANSFORM, COMPONENT_DATA_SIZE_DEFAULT))
	{
		// Error: Invalid transform allocation
		return false;
	}

	// Initialize collision components
	if (!EntityFactoryCreateComponents(&EntityPointFactory,
		COMPONENT_DATA_COLLISION_SPHERE, COMPONENT_DATA_SIZE_DEFAULT))
	{
		// Error: Invalid collision allocation
		return false;
	}

	// Initialize render components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
		if (!EntityFactoryCreateComponents(&EntityPointFactory,
			COMPONENT_DATA_RENDER, sizeof(struct PointRenderData)))
		{
			// Error: Invalid render allocation
			return false;
		}
	#endif
}

////////////////////////////////////////////////////////////
/// Destroy component pool of point factory
////////////////////////////////////////////////////////////
bool PointFactoryDestroy()
{
	// Initialize transform components
	if (!EntityFactoryCreateComponents(&EntityPointFactory,
		COMPONENT_DATA_TRANSFORM, COMPONENT_DATA_SIZE_DEFAULT))
	{
		// Error: Invalid transform deallocation
		return false;
	}

	// Initialize collision components
	if (!EntityFactoryCreateComponents(&EntityPointFactory,
		COMPONENT_DATA_COLLISION_SPHERE, COMPONENT_DATA_SIZE_DEFAULT))
	{
		// Error: Invalid collision deallocation
		return false;
	}

	// Initialize render components
	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
		if (!EntityFactoryCreateComponents(&EntityPointFactory,
			COMPONENT_DATA_RENDER, sizeof(struct PointRenderData)))
		{
			// Error: Invalid render deallocation
			return false;
		}
	#endif
}

////////////////////////////////////////////////////////////
/// Create a point
////////////////////////////////////////////////////////////
struct EntityType * PointCreate(uint32 Index)
{
	/*
	struct ComponentTransformData	Transform;
	struct ComponentCollisionData	Collision;

	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
		struct PointRenderData		Render;
	#endif
		*/

	///////////////

	struct EntityType * Entity = EntityCreate(Index, ENTITY_TYPE_POINT);

	if (Entity)
	{
		
	}

	/*
	struct PointType * Point = (struct PointType*)(MemoryAllocate(sizeof(struct PointType)));

	if (Point)
	{
		Color4ubSet(&Point->Color, POINT_COLOR_DEFAULT);

		Point->Size = POINT_SIZE_DEFAULT;

		return Point;
	}

	return NULL;
	*/
}


////////////////////////////////////////////////////////////
/// Initialize point properties
////////////////////////////////////////////////////////////
struct EntityType * PointInitialize(struct EntityType * Entity, char * Name, float Size)
{
	if (Point)
	{
		if (Size <= 0.0f)
		{
			Point->Size = POINT_SIZE_DEFAULT;
		}
		else
		{
			Point->Size = Size;
		}

		if (!Color)
		{
			Color4ubSet(&Point->Color, POINT_COLOR_DEFAULT);
		}
		else
		{
			Color4ubCopy(&Point->Color, Color);
		}
	}

	return Point;
}

////////////////////////////////////////////////////////////
/// Destroy a point
////////////////////////////////////////////////////////////
void PointDestroy(struct EntityType * Entity)
{
	MemoryDeallocate(Point);
}

////////////////////////////////////////////////////////////
/// Update a point
////////////////////////////////////////////////////////////
void PointUpdate(struct EntityType * Entity, float ElapsedTime)
{
	// Nothing here
}
