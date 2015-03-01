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
// Definitions
////////////////////////////////////////////////////////////
#define SET_MAX_LOAD_FACTOR		0.75
#define SET_MID_LOAD_FACTOR		0.40
#define SET_MIN_LOAD_FACTOR		0.0
#define SET_MIN_BUCKETS_SIZE	128
#define SET_VALUE_INVALID		0xFF

////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////
//#define SetGetNodeSize(SetData)	\
//	(sizeof(struct SetNodeType) - 1 + SetData->TypeSize)

#define SetGetNodeSize(SetData)	\
	(OffsetOf(struct SetNodeType, Value) + SetData->TypeSize)

#define SetGetBucketImpl(Buckets, Index, NodeSize) \
	(SetNode)(((uint8 *)(Buckets)) + (NodeSize * Index))

#define SetGetBucket(SetData, Index) \
	SetGetBucketImpl(SetData->Buckets, Index, SetGetNodeSize(SetData))

#define SetGetBucketValuePtr(Node) \
	(void *)(&Node->Value[0])

#define SetIsNodeValid(Node) \
	(Node->Hash != SET_HASH_INVALID && Node->Value[0] != SET_VALUE_INVALID)

#define SetIsNodeNotValid(Node) \
	(Node->Hash == SET_HASH_INVALID && Node->Value[0] == SET_VALUE_INVALID)

////////////////////////////////////////////////////////////
// Data structure
////////////////////////////////////////////////////////////
struct SetNodeType
{
	SetHashType		Hash;			///< Hash node key
	uint8			Value[1];		///< Value node holds (contiguously allocated)
};

struct SetType
{
	uinteger		Size;			///< Current number of buckets used
	uinteger		TypeSize;		///< Size of data type that holds the set
	uinteger		BucketsSize;	///< Number of buckets set can hold
	SetNode			Buckets;		///< Array of buckets
	SetHashCallback	HashFunc;		///< Hash function pointer
	CompareCallback	CompareFunc;	///< Compare function pointer
};

struct SetIteratorType
{
	Set				SetData;		///< Pointer to the set
	uinteger		Bucket;			///< Id of the bucket
	SetNode			Node;			///< Pointer to node of set
};

////////////////////////////////////////////////////////////
///  If is sure that the hash function cant't return the same
///  value for two different objects, the CompareFunc
///  argument can be set to NULL. In this case the hash value
///  will be used to compare if two objects are the same.
///  
///  If a CompareFunc is passed it will be used for final
///  compare if two object are equal. Only the operator
///  OPERATOR_EQUAL needs to be implemented by CompareFunc.
////////////////////////////////////////////////////////////

SetNode SetFindNode(Set SetData, void * Value, SetHashType Hash)
{
    SetNode Node;

	uinteger Bucket = Hash % SetData->BucketsSize;

	if (SetData->CompareFunc && Value)
	{
		Node = SetGetBucket(SetData, Bucket);

		if (Node->Hash == Hash && (SetData->CompareFunc(SetGetBucketValuePtr(Node), Value)))
		{
			return Node;
		}
	}
	else
	{
		Node = SetGetBucket(SetData, Bucket);

		if (Node->Hash == Hash)
		{
			return Node;
		}
	}

    return NULL;
}

Set SetCreate(uinteger TypeSize, SetHashCallback HashFunc, CompareCallback CompareFunc)
{
	if (HashFunc)
	{
		Set SetData = (struct SetType *)MemoryAllocate(sizeof(struct SetType));

		if (SetData)
		{
			uinteger BucketsMemSize;

			SetData->TypeSize = TypeSize;

			BucketsMemSize = SetGetNodeSize(SetData) * SET_MIN_BUCKETS_SIZE;

			SetData->BucketsSize = SET_MIN_BUCKETS_SIZE;

			SetData->Buckets = (SetNode)MemoryAllocate(BucketsMemSize);

			if (SetData->Buckets)
			{
				uinteger i;

				for (i = 0; i < SetData->BucketsSize; ++i)
				{
					SetNode Bucket = SetGetBucket(SetData, i);

					Bucket->Hash = SET_HASH_INVALID;
					Bucket->Value[0] = SET_VALUE_INVALID;
				}

				SetData->Size = 0;
				SetData->HashFunc = HashFunc;
				SetData->CompareFunc = CompareFunc;

				return SetData;
			}
			else
			{
				MemoryDeallocate(SetData);
			}
		}
	}

    return NULL;
}

Set SetCreateHashOnly(uinteger TypeSize, SetHashCallback HashFunc)
{
    return SetCreate(TypeSize, HashFunc, NULL);
}

void SetDestroy(Set SetData)
{
    if (SetData)
    {
        SetClear(SetData);

        MemoryDeallocate(SetData->Buckets);

		MemoryDeallocate(SetData);
    }
}

uinteger SetGetSize(Set SetData)
{
	return SetData->Size;
}

bool SetInsert(Set SetData, void * Value)
{
    SetHashType Hash = SetData->HashFunc(Value);
    
	uinteger Bucket = Hash % SetData->BucketsSize;

    SetNode Node = SetFindNode(SetData, Value, Hash);

    if (Node != NULL)
    {
        return false;
    }

	Node = SetGetBucket(SetData, Bucket);

	Node->Hash = Hash;
    
	MemoryCopy(SetGetBucketValuePtr(Node), Value, SetData->TypeSize);

    ++SetData->Size;

    SetRehash(SetData);

    return true;
}

void SetRemoveByHash(Set SetData, SetHashType Hash)
{
	uinteger Bucket = Hash % SetData->BucketsSize;

	SetNode Node = SetFindNode(SetData, NULL, Hash);

	if (Node != NULL)
	{
		Node->Hash = SET_HASH_INVALID;
		Node->Value[0] = SET_VALUE_INVALID;
	}

	--SetData->Size;

	SetRehash(SetData);
}

void SetClear(Set SetData)
{
	uinteger i;

	for (i = 0; i < SetData->BucketsSize; ++i)
	{
		SetNode Bucket = SetGetBucket(SetData, i);

		Bucket->Hash = SET_HASH_INVALID;
		Bucket->Value[0] = SET_VALUE_INVALID;
	}

    SetData->Size = 0;

    SetRehash(SetData);
}

bool SetHasValue(Set SetData, void * Value)
{
    SetHashType Hash = SetData->HashFunc(Value);
	
	uinteger Bucket = Hash % SetData->BucketsSize;

    SetNode Node = SetFindNode(SetData, Value, Hash);

    return (Node != NULL);
}

void * SetGetValueByHash(Set SetData, SetHashType Hash)
{
	SetNode Node = SetFindNode(SetData, NULL, Hash);

	if (Node)
	{
		return SetGetBucketValuePtr(Node);
	}

	return NULL;
}

void SetRehash(Set SetData)
{
    double LoadFactor = (double)SetData->Size / (double)SetData->BucketsSize;

    if (LoadFactor > SET_MAX_LOAD_FACTOR || LoadFactor < SET_MIN_LOAD_FACTOR)
    {
        uinteger NewBucketsSize = (uinteger)(SetData->Size / SET_MID_LOAD_FACTOR);

        if (NewBucketsSize < SET_MIN_BUCKETS_SIZE)
        {
            NewBucketsSize = SET_MIN_BUCKETS_SIZE;
        }

        if (NewBucketsSize != SetData->BucketsSize)
        {
			uinteger NewBucketsMemSize = SetGetNodeSize(SetData) * NewBucketsSize;
			SetNode Node, NewNode;
            uinteger Bucket, NewBucket;

            SetNode NewBuckets = (SetNode)MemoryAllocate(NewBucketsMemSize);

			if (NewBuckets)
			{
				uinteger i;

				for (i = 0; i < NewBucketsSize; ++i)
				{
					SetNode Bucket = SetGetBucketImpl(NewBuckets, i, SetGetNodeSize(SetData));

					Bucket->Hash = SET_HASH_INVALID;
					Bucket->Value[0] = SET_VALUE_INVALID;
				}

				for (Bucket = 0; Bucket < SetData->BucketsSize; ++Bucket)
				{
					Node = SetGetBucket(SetData, Bucket);

					if (SetIsNodeValid(Node))
					{
						NewBucket = Node->Hash % NewBucketsSize;

						NewNode = SetGetBucketImpl(NewBuckets, NewBucket, SetGetNodeSize(SetData));

						NewNode->Hash = Node->Hash;

						MemoryCopy(SetGetBucketValuePtr(NewNode), SetGetBucketValuePtr(Node), SetData->TypeSize);
					}
				}

				MemoryDeallocate(SetData->Buckets);

				SetData->BucketsSize = NewBucketsSize;
				SetData->Buckets = NewBuckets;
			}
        }
    }
}

bool SetIteratorBegin(Set SetData, SetIterator Iterator)
{
    if (Iterator && SetData)
    {
        Iterator->SetData = SetData;
        Iterator->Bucket = 0;
		Iterator->Node = SetGetBucket(Iterator->SetData, Iterator->Bucket);

        return true;
    }

    return false;
}

bool SetIteratorNext(SetIterator Iterator)
{
	if (Iterator->Bucket < Iterator->SetData->BucketsSize)
	{
		do
		{
			Iterator->Node = SetGetBucket(Iterator->SetData, ++Iterator->Bucket);
		} while (SetIsNodeNotValid(Iterator->Node) && Iterator->Bucket < Iterator->SetData->BucketsSize);

		return SetIsNodeValid(Iterator->Node);
	}

    return false;
}

bool SetIteratorEnd(SetIterator Iterator)
{
    return (Iterator->Node == NULL);
}

void * SetIteratorValue(SetIterator Iterator)
{
	if (Iterator->Node && SetIsNodeValid(Iterator->Node))
    {
		return SetGetBucketValuePtr(Iterator->Node);
    }

    return NULL;
}
