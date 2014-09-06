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
#include <System/DataTypes/Set.h>

////////////////////////////////////////////////////////////
//  If is sure that the hash function cant't return the same
//  value for two different objects, the CompareFunc
//  argument can be set to NULL. In this case the hash value
//  will be used to compare if two objects are the same.
//  
//  If a CompareFunc is passed it will be used for final
//  compare if two object are equal. Only the operator
//  OPERATOR_EQUAL needs to be implemented by CompareFunc.
////////////////////////////////////////////////////////////

struct SetNodeType * SetFindNode(struct SetType * Set, void * Value, uint32 Hash)
{
    struct SetNodeType * Node;

    if (Set->CompareFunc)
    {
        for (Node = Set->Buckets[Hash % Set->BucketsSize]; Node != NULL; Node = Node->Next)
        {
            if (Node->Hash == Hash && (Set->CompareFunc(Node->Value, Value) & OPERATOR_EQUAL))
            {
                return Node;
            }
        }
    }
    else
    {
        for (Node = Set->Buckets[Hash % Set->BucketsSize]; Node != NULL; Node = Node->Next)
        {
            if (Node->Hash == Hash)
            {
                return Node;
            }
        }
    }

    return NULL;
}

bool SetCreate(struct SetType * Set, SetHashCallback HashFunc, CompareCallback CompareFunc)
{
    if (Set && HashFunc)
    {
        uinteger BucketsMemSize = sizeof(struct SetNodeType *) * SET_MIN_BUCKETS_SIZE;

        Set->BucketsSize = SET_MIN_BUCKETS_SIZE;
        Set->Buckets = (struct SetNodeType **)MemoryAllocate(BucketsMemSize);
        MemorySet(Set->Buckets, 0, BucketsMemSize);

        Set->Size = 0;
        Set->HashFunc = HashFunc;
        Set->CompareFunc = CompareFunc;

        return true;
    }

    return false;
}

bool SetCreateHashOnly(struct SetType * Set, SetHashCallback HashFunc)
{
    return SetCreate(Set, HashFunc, NULL);
}

void SetDestroy(struct SetType * Set)
{
    if (Set)
    {
        SetClear(Set);
        MemoryDeallocate(Set->Buckets);
    }
}

bool SetInsert(struct SetType * Set, void * Value)
{
    uint32 Hash = Set->HashFunc(Value);
    uint32 Bucket = Hash % Set->BucketsSize;

    struct SetNodeType * Node = SetFindNode(Set, Value, Hash);

    if (Node != NULL)
    {
        return false;
    }

    Node = (struct SetNodeType *)MemoryAllocate(sizeof(struct SetNodeType));

    Node->Value = Value;
    Node->Hash = Hash;
    Node->Next = Set->Buckets[Bucket];

    Set->Buckets[Bucket] = Node;
    ++Set->Size;

    SetRehash(Set);

    return true;
}

void SetClear(struct SetType * Set)
{
    struct SetNodeType * Node;
    struct SetNodeType * NextNode;
    uint32 Bucket;

    for (Bucket = 0; Bucket < Set->BucketsSize; ++Bucket)
    {
        Node = Set->Buckets[Bucket];

        while (Node != NULL)
        {
            NextNode = Node->Next;

            MemoryDeallocate(Node);

            Node = NextNode;
        }

        Set->Buckets[Bucket] = NULL;
    }

    Set->Size = 0;

    SetRehash(Set);
}

bool SetHasValue(struct SetType * Set, void * Value)
{
    uint32 Hash = Set->HashFunc(Value);
    uint32 Bucket = Hash % Set->BucketsSize;

    struct SetNodeType * Node = SetFindNode(Set, Value, Hash);

    return Node != NULL;
}

void SetRehash(struct SetType * Set)
{
    double LoadFactor = (double)Set->Size / (double)Set->BucketsSize;

    if (LoadFactor > SET_MAX_LOAD_FACTOR || LoadFactor < SET_MIN_LOAD_FACTOR)
    {
        uint32 NewBucketsSize = (uint32)(Set->Size / SET_MID_LOAD_FACTOR);

        if (NewBucketsSize < SET_MIN_BUCKETS_SIZE)
        {
            NewBucketsSize = SET_MIN_BUCKETS_SIZE;
        }

        if (NewBucketsSize != Set->BucketsSize)
        {
            size_t NewBucketsMemSize = sizeof(struct SetNodeType *) * NewBucketsSize;
            struct SetNodeType * Node;
            struct SetNodeType * NextNode;
            uint32 Bucket;
            uint32 NewBucket;

            struct SetNodeType ** NewBuckets = (struct SetNodeType **)MemoryAllocate(NewBucketsMemSize);
            MemorySet(NewBuckets, 0, NewBucketsMemSize);

            for (Bucket = 0; Bucket < Set->BucketsSize; ++Bucket)
            {
                Node = Set->Buckets[Bucket];

                while (Node != NULL)
                {
                    NextNode = Node->Next;

                    NewBucket = Node->Hash % NewBucketsSize;
                    Node->Next = NewBuckets[NewBucket];
                    NewBuckets[NewBucket] = Node;

                    Node = NextNode;
                }
            }

            MemoryDeallocate(Set->Buckets);

            Set->BucketsSize = NewBucketsSize;
            Set->Buckets = NewBuckets;
        }
    }
}

bool SetIteratorBegin(struct SetIterator * Iterator, struct SetType * Set)
{
    if (Iterator && Set)
    {
        Iterator->Set = Set;
        Iterator->Bucket = -1;
        Iterator->Node = NULL;

        SetIteratorNext(Iterator);

        return true;
    }

    return false;
}

bool SetIteratorNext(struct SetIterator * Iterator)
{
    if (Iterator->Node == NULL)
    {
        while (Iterator->Bucket + 1 < Iterator->Set->BucketsSize && Iterator->Node == NULL)
        {
            ++Iterator->Bucket;
            Iterator->Node = Iterator->Set->Buckets[Iterator->Bucket];
        }
    }
    else
    {
        Iterator->Node = Iterator->Node->Next;

        if (Iterator->Node == NULL)
        {
            SetIteratorNext(Iterator);
        }
    }

    return Iterator->Node == NULL;
}

bool SetIteratorEnd(struct SetIterator * Iterator)
{
    return (Iterator->Node == NULL);
}

void * SetIteratorValue(struct SetIterator * Iterator)
{
    if (Iterator->Node)
    {
        return Iterator->Node->Value;
    }

    return NULL;
}
