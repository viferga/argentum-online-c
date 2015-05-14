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
#include <Metadata/Storage.h>
#include <DataType/List.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define METADATA_STORAGE_POOL_SIZE_DEFAULT		0xFFUL

typedef uint8 *	MetadataStorageData;
typedef uint32	MetadataStorageDataPtr;

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
typedef struct MetadataStorageDataRegionType
{
	MetadataStorageDataPtr Ptr;
	MetadataStorageDataSize Size;
} MetadataStorageDataRegionType;

typedef struct MetadataStoragePool
{
	MetadataStorageData		Data;			///< Data of the pool
	MetadataStorageDataPtr	DataCurrentPtr;	///< Current pointer of the pool
	MetadataStorageDataSize	DataSize;		///< Size of data allocated
	MetadataStorageDataSize	GapSize;		///< Size in bytes of gap data
	List					GapList;		///< List of gaps in data pool (MetadataStorageDataRegionType)
	Set						ResourceList;	///< Set containing pointers to the data (MetadataStorageIndexType -> MetadataStorageDataPtr)
	List					FreeIdList;		///< List referencing to free ids of the set (MetadataStorageIndexType)
} MetadataStoragePool;

struct MetadataStorageType
{
	MetadataStoragePool Pool[METADATA_STORAGE_RESOURCE_SIZE];

	// ...
};

static MetadataStorageType GlobalStorageInstance = NULL;

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Generate a hash for a resource
////////////////////////////////////////////////////////////
MetadataStorageIndexType MetadataStorageResourceHash(void * Index)
{
	return (MetadataStorageIndexType)Index;
}

////////////////////////////////////////////////////////////
/// Reallocate a storage pool
////////////////////////////////////////////////////////////
bool MetadataStorageReallocate(MetadataStorageType Storage)
{

	return false;
}

////////////////////////////////////////////////////////////
/// Create a storage manager
////////////////////////////////////////////////////////////
MetadataStorageType MetadataStorageCreate()
{
	struct MetadataStorageType * Storage = MemoryAllocate(sizeof(struct MetadataStorageType));

	if (Storage)
	{
		MetadataStorageResourceType Type;

		for (Type = 0; Type < METADATA_STORAGE_RESOURCE_SIZE; ++Type)
		{
			Storage->Pool[Type].Data = MemoryAllocate(METADATA_STORAGE_POOL_SIZE_DEFAULT * sizeof(uint8));

			if (Storage->Pool[Type].Data)
			{
				Storage->Pool[Type].DataCurrentPtr = 0;
				Storage->Pool[Type].DataSize = METADATA_STORAGE_POOL_SIZE_DEFAULT;
				Storage->Pool[Type].GapSize = 0;
				Storage->Pool[Type].GapList = ListNew(sizeof(MetadataStorageDataRegionType));
				Storage->Pool[Type].ResourceList = SetCreateHashOnly(sizeof(MetadataStorageIndexType), &MetadataStorageResourceHash);
				Storage->Pool[Type].FreeIdList = ListNew(sizeof(MetadataStorageIndexType));
			}
			else
			{
				Storage->Pool[Type].DataCurrentPtr = 0;
				Storage->Pool[Type].DataSize = 0;
				Storage->Pool[Type].GapSize = 0;
				Storage->Pool[Type].GapList = NULL;
				Storage->Pool[Type].ResourceList = NULL;
				Storage->Pool[Type].FreeIdList = NULL;

			}
		}

		return Storage;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Allocate a resource in the storage manager
////////////////////////////////////////////////////////////
MetadataStorageIndexType MetadataStorageAllocate(MetadataStorageType Storage, MetadataStorageResourceType ResourceType, MetadataStorageDataSize Size)
{

	return 0;
}

////////////////////////////////////////////////////////////
/// Get a resource from the storage manager
////////////////////////////////////////////////////////////
void * MetadataStorageGet(MetadataStorageType Storage, MetadataStorageResourceType ResourceType, MetadataStorageIndexType Index)
{

	return NULL;
}

////////////////////////////////////////////////////////////
/// Deallocate a resource in the storage manager
////////////////////////////////////////////////////////////
void MetadataStorageDeallocate(MetadataStorageType Storage, MetadataStorageResourceType ResourceType, MetadataStorageIndexType Index)
{

}

////////////////////////////////////////////////////////////
/// Clear a storage manager
////////////////////////////////////////////////////////////
void MetadataStorageClear(MetadataStorageType Storage)
{

}

////////////////////////////////////////////////////////////
/// Destroy a storage manager
////////////////////////////////////////////////////////////
void MetadataStorageDestroy(MetadataStorageType Storage)
{

}
