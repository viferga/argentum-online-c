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
#include <MetaData/MetaManager.h>
#include <DataType/HashMap.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define METADATA_MANAGER_STORAGE_NAME_SIZE			0xFFUL

////////////////////////////////////////////////////////////
// Type definitions
////////////////////////////////////////////////////////////
typedef char MetadataManagerStorageNameImpl[METADATA_MANAGER_STORAGE_NAME_SIZE];

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
typedef struct MetadataManagerStorageBucketType
{
	MetadataManagerStorageNameImpl	Name;		//< Storage name key value
	MetadataStorageType				Storage;	//< Storage reference

} * MetadataManagerStorageBucketType;

typedef struct MetadataManagerImplType
{
	HashMap							DataBase;	//< Map holding all instances of storage

	struct MetadataScopeTypeImpl
	{
		MetadataScopeType			Root;		//< Root scope of the system (todo: refactor into a tree datatype)
		MetadataScopeType			Current;	//< Current scope selected (todo: refactor into a stack datatype)
	} Scope;

} * MetadataManagerImplType;

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////
/// Creates a new storage instance associated to a name
////////////////////////////////////////////////////////////
bool MetadataManagerStorageCreateImpl(MetadataManagerImplType MetadataManagerImpl, MetadataManagerStorageName Name, MetadataStorageType Storage)
{
	if (MetadataManagerImpl && Name && Storage)
	{

	}

	return false;
}

////////////////////////////////////////////////////////////
/// Initialize a metadata manager implementation
////////////////////////////////////////////////////////////
bool MetadataManagerInitializeImpl(MetadataManagerImplType MetadataManagerImpl)
{
	if (MetadataManagerImpl)
	{
		if (MetadataManagerImpl->DataBase == NULL &&
			MetadataManagerImpl->Scope.Root == NULL &&
			MetadataManagerImpl->Scope.Current == NULL)
		{
			// Initialize global scope
			MetadataManagerImpl->Scope.Root = MetadataManagerImpl->Scope.Current = MetadataScopeGlobalInstance();

			if (MetadataManagerImpl->Scope.Root)
			{
				// Initialize storage database
				MetadataManagerImpl->DataBase = HashMapCreate();

				if (MetadataManagerImpl->DataBase)
				{
					if (!HashMapInitializeEx(MetadataManagerImpl->DataBase, &MetadataManagerStorageHash, &MetadataManagerStorageCompare))
					{
						// Destroy on error
						MetadataManagerDestroyImpl(MetadataManagerImpl);

						// Invalid database initialization
						return false;
					}
					else
					{
						// Insert global storage into database
						if (MetadataManagerStorageCreateImpl(MetadataManagerImpl, METADATA_STORAGE_GLOBAL_NAME, MetadataStorageGlobalInstance()))
						{
							return true;
						}
						else
						{
							// Destroy on error
							MetadataManagerDestroyImpl(MetadataManagerImpl);

							// Invalid storage insertion
							return false;
						}
					}
				}
			}
			else
			{
				// Invalid scope
				return false;
			}
		}

		// Already initialized
		return true;
	}

	// Invalid metadata manager impl instance
	return false;
}


////////////////////////////////////////////////////////////
/// Destroy a metadata manager implementation
////////////////////////////////////////////////////////////
void MetadataManagerDestroyImpl(MetadataManagerImplType MetadataManagerImpl)
{
	if (MetadataManagerImpl)
	{
		// Destroy database
		if (MetadataManagerImpl->DataBase != NULL)
		{
			// Iterate through database map and delete each bucket
			HashMapIterator Iterator;

			if (HashMapIteratorBegin(&Iterator, MetadataManagerImpl->DataBase))
			{
				do
				{
					MetadataManagerStorageBucketType Data = (MetadataManagerStorageBucketType)HashMapIteratorData(&Iterator);

					if (Data)
					{
						// Destroy storage
						MetadataStorageDestroy(Data->Storage);

						// Clear bucket memory
						MemoryDeallocate(Data);
					}

				} while (HashMapIteratorNext(&Iterator) && !HashMapIteratorEnd(&Iterator));
			}


			// Destroy hash map
			HashMapDestroy(MetadataManagerImpl->DataBase);
		}
		
		
		if (MetadataManagerImpl->Scope.Root != NULL)
		{
			// Clear root scope
			MetadataScopeDestroy(MetadataManagerImpl->Scope.Root);

			// Set current to null
			MetadataManagerImpl->Scope.Current = NULL;
		}

	}
}

////////////////////////////////////////////////////////////
/// Get global metadata manager instance implementation
////////////////////////////////////////////////////////////
MetadataManagerImplType MetadataManagerGlobalInstanceImpl()
{
	static struct MetadataManagerImplType GlobalMetadataManagerInstanceImpl =
	{
		TypeInit(DataBase, NULL),
		ExprInit(Scope,
			TypeInit(Root, NULL),
			TypeInit(Current, NULL)
		)
	};

	// Static initialization of implementation
	MetadataManagerInitializeImpl(&GlobalMetadataManagerInstanceImpl);

	return &GlobalMetadataManagerInstanceImpl;
}


















////////////////////////////////////////////////////////////
/// Get global metadata manager instance interface
////////////////////////////////////////////////////////////
MetadataManagerType MetadataManagerGlobalInstance()
{
	static struct MetadataManagerType GlobalMetadataManagerInstance =
	{
		// Type block

		// Value block

		// Reference block

		// Parameter block

		// Function block

		// Object block

		// Annotation block

		// Runtime block

		// Scope block
		TypeInit(ScopeCreate, NULL),
		TypeInit(ScopeBegin, NULL),
		TypeInit(ScopeEnd, NULL),
		TypeInit(ScopeDestroy, NULL),

		// Storage block
		TypeInit(StorageCreate, NULL),
		TypeInit(StorageAttachScope, NULL),
		TypeInit(StorageDestroy, NULL),

		// General block
		TypeInit(Destroy, NULL)
	};

	// Perform static implementation initialization if required
	MetadataManagerGlobalInstanceImpl();

	// Return the interface
	return &GlobalMetadataManagerInstance;
}
