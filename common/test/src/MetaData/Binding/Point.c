/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//  A cross-platform mmorpg which keeps the original essence of
//  Argentum Online created by Pablo Ignacio Marquez (Gulfas Morgolock),
//  as combats, magics, guilds, although it has new implementations such as
//  3D graphics engine, new gameplay, and a better performance, among others.
//
//  Copyright (C) 2009-2015 Vicente Ferrer Garcia (Parra) - vic798@gmail.com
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
#include <Point.h>
#include <Memory/General.h>

#include <System/IOHelper.h> // todo: refactor

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Print point information
////////////////////////////////////////////////////////////
void PointPrint(PointType * Point)
{
	printf("Point instance <%p>: X (%f), Y (%f)\n", (void *)Point, Point->X, Point->Y);
}

////////////////////////////////////////////////////////////
/// Move a point
////////////////////////////////////////////////////////////
void PointMove(PointType * Point, float X, float Y)
{
	Point->X = X;
	Point->Y = Y;
}

////////////////////////////////////////////////////////////
/// Destroy a point instance
////////////////////////////////////////////////////////////
void PointDestroy(PointType * Point)
{
	if (Point)
	{
		MemmoryDeallocate(Point);
	}
}

////////////////////////////////////////////////////////////
/// Create a point instance
////////////////////////////////////////////////////////////
PointType * PointCreate(float X, float Y)
{
	PointType * Point = MemoryAllocate(sizeof(struct PointType));

	if (Point)
	{
		Point->X = X;
		Point->Y = Y;
		Point->Print = &PointPrint;
		Point->Move = &PointMove;
		Point->Destroy = &PointDestroy;
	}

	return Point;
}
