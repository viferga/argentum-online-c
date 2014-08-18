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

#ifndef SYSTEM_DATATYPES_SET_H
#define SYSTEM_DATATYPES_SET_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>
#include <System/DataTypes/Operator.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define SET_MAX_LOAD_FACTOR 0.40
#define SET_MID_LOAD_FACTOR 0.75
#define SET_MIN_LOAD_FACTOR 0.0
#define SET_MIN_BUCKETS_SIZE 128

typedef uint32(*SetHashCallback)(void *);

////////////////////////////////////////////////////////////
// Data structure
////////////////////////////////////////////////////////////
struct SetNodeType
{
    void               * Value;
    uint32               Hash;
    struct SetNodeType * Next;
};

struct SetType
{
    uint32                 Size;
    uint32                 BucketsSize;
    struct SetNodeType  ** Buckets;
    SetHashCallback        HashFunc;
    CompareCallback        CompareFunc;
};

struct SetIterator
{
	struct SetType     * Set;
	uint32               Bucket;
	struct SetNodeType * Node;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

bool SetCreate(struct SetType * Set, SetHashCallback HashFunc, CompareCallback CompareFunc);
bool SetCreateHashOnly(struct SetType * Set, SetHashCallback HashFunc);
void SetDestroy(struct SetType * Set);

bool SetInsert(struct SetType * Set, void * Value);
void SetClear(struct SetType * Set);
bool SetHasValue(struct SetType * Set, void * Value);

void SetRehash(struct SetType * Set);

bool SetIteratorBegin(struct SetIterator * Iterator, struct SetType * Set);
bool SetIteratorNext(struct SetIterator * Iterator);
bool SetIteratorEnd(struct SetIterator * Iterator);
void * SetIteratorValue(struct SetIterator * Iterator);

#endif // SYSTEM_DATATYPES_SET_H
