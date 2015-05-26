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

#ifndef	METADATA_MANAGER_H
#define METADATA_MANAGER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <MetaData/Value.h>
#include <MetaData/Reference.h>
#include <MetaData/Parameter.h>
#include <MetaData/Function.h>
#include <MetaData/Object.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////
// Type definitions
////////////////////////////////////////////////////////////
typedef char * MetadataManagerStorageName;

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
typedef struct MetadataManagerType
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
	bool (*ScopeCreate)(MetadataScopeName, MetadataManagerStorageName);
	bool (*ScopeBegin)(MetadataScopeName);
	bool (*ScopeEnd)(MetadataScopeName);
	bool (*ScopeDestroy)(MetadataScopeName);

	// Storage block
	bool (*StorageCreate)(MetadataManagerStorageName);
	bool (*StorageAttachScope)(MetadataManagerStorageName, MetadataScopeName);
	bool (*StorageDestroy)(MetadataManagerStorageName);

	// General block
	void (*Destroy)();

} * MetadataManagerType;

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Get global metadata manager instance
////////////////////////////////////////////////////////////
MetadataManagerType MetadataManagerGlobalInstance();

#endif // METADATA_MANAGER_H
