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
#include <DataType/HashMap.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Find a node by key and hash on a hash map
////////////////////////////////////////////////////////////
struct HashMapNodeType * HashMapFindNode(struct HashMapType * HashMap, void * Key, uint32 Hash)
{
	struct HashMapNodeType * Node;

	if (HashMap->CompareFunc)
	{
		for (Node = HashMap->Buckets[Hash % HashMap->BucketsSize]; Node != NULL; Node = Node->Next)
		{
			if (Node->Hash == Hash && (HashMap->CompareFunc(Node->Pair.Key, Key) & OPERATOR_EQUAL))
			{
				return Node;
			}
		}
	}
	else
	{
		for (Node = HashMap->Buckets[Hash % HashMap->BucketsSize]; Node != NULL; Node = Node->Next)
		{
			if (Node->Hash == Hash)
			{
				return Node;
			}
		}
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Create a hash map
////////////////////////////////////////////////////////////
struct HashMapType * HashMapCreate()
{
	struct HashMapType * HashMap = (struct HashMapType *)MemoryAllocate(sizeof(struct HashMapType));

	if (HashMap)
	{
		HashMap->Buckets = NULL;

		HashMap->BucketsSize = 0;

		if (HashMapInitialize(HashMap, HashGetCallbackDefault()))
		{
			return HashMap;
		}
		else
		{
			MemoryDeallocate(HashMap);

			return NULL;
		}
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Create a hash map with custom hash function
////////////////////////////////////////////////////////////
bool HashMapInitialize(struct HashMapType * HashMap, HashCallback HashFunc)
{
	return HashMapInitializeEx(HashMap, HashFunc, NULL);
}

////////////////////////////////////////////////////////////
/// Create a hash map with custom hash and compare functions
////////////////////////////////////////////////////////////
bool HashMapInitializeEx(struct HashMapType * HashMap, HashCallback HashFunc, CompareCallback CompareFunc)
{
    if (HashMap && HashFunc)
	{
		if (HashMap->Buckets == NULL && HashMap->BucketsSize == 0)
		{
			uinteger BucketsMemSize = sizeof(struct HashMapNodeType *) * HASH_MAP_MIN_BUCKETS_SIZE;

			HashMap->BucketsSize = HASH_MAP_MIN_BUCKETS_SIZE;

			HashMap->Size = 0;

			HashMap->Buckets = (struct HashMapNodeType **)MemoryAllocate(BucketsMemSize);
			
			if (HashMap->Buckets)
			{
				MemorySet(HashMap->Buckets, 0, BucketsMemSize);
			}
			else
			{
				// Handle error
				return false;
			}
		}

        HashMap->HashFunc = HashFunc;

        HashMap->CompareFunc = CompareFunc;

        return true;
    }

    return false;
}

////////////////////////////////////////////////////////////
/// Destroy a hash map
////////////////////////////////////////////////////////////
void HashMapDestroy(struct HashMapType * HashMap)
{
	if (HashMap)
	{
		// Clear all entries
        HashMapClear(HashMap);

		// Deallocate table
        MemoryDeallocate(HashMap->Buckets);

		// Deallocate map
		MemoryDeallocate(HashMap);
    }
}

////////////////////////////////////////////////////////////
/// Insert data by key into a hash map
////////////////////////////////////////////////////////////
bool HashMapInsert(struct HashMapType * HashMap, void * Key, void * Data)
{
	uint32 Hash = HashMap->HashFunc(Key);

	// On invalid hash, never insert it
	if (Hash != HASH_MAP_HASH_INVALID)
	{
		uint32 Bucket = Hash % HashMap->BucketsSize;

		struct HashMapNodeType * Node = HashMapFindNode(HashMap, Key, Hash);

		if (Node != NULL)
		{
			// warning: what happens here? memory will be not released, and pointer lost.
			// Node->Pair.Data = Data;

			return true;
		}

		Node = (struct HashMapNodeType *)MemoryAllocate(sizeof(struct HashMapNodeType));

		if (Node)
		{
			Node->Pair.Key = Key;
			Node->Pair.Data = Data;
			Node->Hash = Hash;
			Node->Next = HashMap->Buckets[Bucket];

			HashMap->Buckets[Bucket] = Node;

			++HashMap->Size;

			HashMapResize(HashMap);

			return true;
		}
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Remove data by key from a hash map
////////////////////////////////////////////////////////////
bool HashMapRemove(struct HashMapType * HashMap, void * Key)
{
	uint32 Hash = HashMap->HashFunc(Key);
	
	uint32 Bucket = Hash % HashMap->BucketsSize;
	
	struct HashMapNodeType * Node, * Prev = NULL;

	if (HashMap->CompareFunc)
	{
		for (Node = HashMap->Buckets[Bucket]; Node != NULL; Prev = Node, Node = Node->Next)
		{
			if (Node->Hash == Hash && (HashMap->CompareFunc(Node->Pair.Key, Key) & OPERATOR_EQUAL))
			{
				// Remove
				if (Prev)
				{
					Prev->Next = Node->Next;
				}
				else
				{
					HashMap->Buckets[Bucket] = Node->Next;
				}

				// Clear node memory
				MemoryDeallocate(Node);

				return true;
			}
		}
	}
	else
	{
		for (Node = HashMap->Buckets[Bucket]; Node != NULL; Prev = Node, Node = Node->Next)
		{
			if (Node->Hash == Hash)
			{
				// Remove
				if (Prev)
				{
					Prev->Next = Node->Next;
				}
				else
				{
					HashMap->Buckets[Bucket] = Node->Next;
				}

				// Clear node memory
				MemoryDeallocate(Node);

				return true;
			}
		}
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Get data by key from a hash map
////////////////////////////////////////////////////////////
void * HashMapGet(struct HashMapType * HashMap, void * Key)
{
	uint32 Hash = HashMap->HashFunc(Key);

	struct HashMapNodeType * Node = HashMapFindNode(HashMap, Key, Hash);

	if (Node != NULL)
	{
		return Node->Pair.Data;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Clear a hash map
////////////////////////////////////////////////////////////
void HashMapClear(struct HashMapType * HashMap)
{
	uint32 Bucket;
	struct HashMapNodeType * Node, * Next;
	
	for (Bucket = 0; Bucket < HashMap->BucketsSize; ++Bucket)
	{
		Node = HashMap->Buckets[Bucket];

		while (Node != NULL)
		{
			Next = Node->Next;

			MemoryDeallocate(Node);

			Node = Next;
		}

		HashMap->Buckets[Bucket] = NULL;
	}

	HashMap->Size = 0;

	HashMapResize(HashMap);
}

////////////////////////////////////////////////////////////
/// Resize a hash map
////////////////////////////////////////////////////////////
void HashMapResize(struct HashMapType * HashMap)
{
	double LoadFactor = (double)HashMap->Size / (double)HashMap->BucketsSize;

	if (LoadFactor > HASH_MAP_MAX_LOAD_FACTOR || LoadFactor < HASH_MAP_MIN_LOAD_FACTOR)
	{
		uinteger NewBucketsSize = (uinteger)(HashMap->Size / HASH_MAP_MID_LOAD_FACTOR);

		if (NewBucketsSize < HASH_MAP_MIN_BUCKETS_SIZE)
		{
			NewBucketsSize = HASH_MAP_MIN_BUCKETS_SIZE;
		}

		if (NewBucketsSize != HashMap->BucketsSize)
		{
			uinteger NewBucketsMemSize = sizeof(struct HashMapNodeType *) * NewBucketsSize;
			struct HashMapNodeType * Node, * Next;
			uinteger Bucket, NewBucket;

			struct HashMapNodeType ** NewBuckets = (struct HashMapNodeType **)MemoryAllocate(NewBucketsMemSize);

			if (NewBuckets)
			{
				MemorySet(NewBuckets, 0, NewBucketsMemSize);

				for (Bucket = 0; Bucket < HashMap->BucketsSize; ++Bucket)
				{
					Node = HashMap->Buckets[Bucket];

					while (Node != NULL)
					{
						Next = Node->Next;

						NewBucket = Node->Hash % NewBucketsSize;

						Node->Next = NewBuckets[NewBucket];

						NewBuckets[NewBucket] = Node;

						Node = Next;
					}
				}
			}
			else
			{
				// Handle error
			}
		}
	}
}

////////////////////////////////////////////////////////////
/// Initialize iteration to first bucket of a hash map
////////////////////////////////////////////////////////////
bool HashMapIteratorBegin(struct HashMapIterator * Iterator, struct HashMapType * HashMap)
{
	if (Iterator && HashMap && HashMap->Size > 0)
	{

		Iterator->HashMap = HashMap;
		Iterator->Bucket = -1;
		Iterator->Node = NULL;

		HashMapIteratorNext(Iterator);

		return true;
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Skip to the next iterator of a hash map
////////////////////////////////////////////////////////////
bool HashMapIteratorNext(struct HashMapIterator * Iterator)
{
	if (Iterator->Node == NULL)
	{
		while (Iterator->Bucket + 1 < Iterator->HashMap->BucketsSize && Iterator->Node == NULL)
		{
			Iterator->Node = Iterator->HashMap->Buckets[++Iterator->Bucket];
		}
	}
	else
	{
		Iterator->Node = Iterator->Node->Next;

		if (Iterator->Node == NULL)
		{
			HashMapIteratorNext(Iterator);
		}
	}

	return (Iterator->Node != NULL);
}

////////////////////////////////////////////////////////////
/// Check where iterator of a hash map is at the end
////////////////////////////////////////////////////////////
bool HashMapIteratorEnd(struct HashMapIterator * Iterator)
{
	return (Iterator->Node == NULL);
}

////////////////////////////////////////////////////////////
/// Retreive data of an iterator
////////////////////////////////////////////////////////////
void * HashMapIteratorData(struct HashMapIterator * Iterator)
{
	if (Iterator && Iterator->Node)
	{
		return Iterator->Node->Pair.Data;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Retreive key of an iterator
////////////////////////////////////////////////////////////
void * HashMapIteratorKey(struct HashMapIterator * Iterator)
{
	if (Iterator && Iterator->Node)
	{
		return Iterator->Node->Pair.Key;
	}

	return NULL;
}