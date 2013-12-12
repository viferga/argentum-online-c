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

#ifndef SYSTEM_DATATYPES_LIST_H
#define SYSTEM_DATATYPES_LIST_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

////////////////////////////////////////////////////////////
// Data structure
////////////////////////////////////////////////////////////
struct ListNode
{
	struct ListNode * Previous;
	struct ListNode * Next;
//	uint32			  Type;
	int8			  Data[1];
};

struct ListType
{
	struct ListNode * Head;
	struct ListNode * Tail;
	uint32			  Size;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

// http://stackoverflow.com/questions/3274472/c-double-linked-list-with-abstract-data-type

#endif // SYSTEM_DATATYPES_LIST_H