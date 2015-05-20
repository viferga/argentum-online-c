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

#ifndef	METADATA_SCOPE_H
#define METADATA_SCOPE_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <MetaData/Storage.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define METADATA_SCOPE_NAME_LENGTH		0xFFUL

////////////////////////////////////////////////////////////
// Type definitions
////////////////////////////////////////////////////////////
typedef char MetadataScopeName[METADATA_SCOPE_NAME_LENGTH];
typedef struct MetadataScopeType * MetadataScopeType;

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////
/// Retreive scope asociated to storage index and type
////////////////////////////////////////////////////////////
MetadataScopeType MetadataScopeGetByStorageIndex(MetadataStorageIndexType Index, MetadataStorageResourceType Type);

////////////////////////////////////////////////////////////
/// Retreive name asociated to a scope
////////////////////////////////////////////////////////////
MetadataScopeName * MetadataScopeGetName(MetadataScopeType Scope);

////////////////////////////////////////////////////////////
/// Retreive storage asociated to a scope
////////////////////////////////////////////////////////////
MetadataStorageType MetadataScopeGetStorage(MetadataScopeType Scope);

#endif // METADATA_SCOPE_H
