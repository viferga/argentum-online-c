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
struct EntityPointFactoryType = {
	ENTITY_TYPE_POINT,
	TypeInit(Create, &EntityPointCreate),
	TypeInit(Destroy, &EntityPointDestroy),
	NULL,
	NULL
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Create a point
////////////////////////////////////////////////////////////
struct PointType * PointCreate()
{
	/*
	struct ComponentTransformData	Transform;
	struct ComponentCollisionData	Collision;

	#if WORLD_BUILD_TYPE_IS(WORLD_BUILD_TYPE_RENDER)
		struct PointRenderData		Render;
	#endif
		*/

	struct PointType * Point = (struct PointType*)(MemoryAllocate(sizeof(struct PointType)));

	if (Point)
	{
		Color4ubSet(&Point->Color, POINT_COLOR_DEFAULT);

		Point->Size = POINT_SIZE_DEFAULT;

		return Point;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Initialize point properties
////////////////////////////////////////////////////////////
struct PointType * PointInitialize(struct PointType * Point, float Size, struct Color4ub * Color)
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
void PointDestroy(struct PointType * Point)
{
	MemoryDeallocate(Point);
}

////////////////////////////////////////////////////////////
/// Update a point
////////////////////////////////////////////////////////////
void PointUpdate(struct PointType * Point, float ElapsedTime)
{
	// Nothing here
}
