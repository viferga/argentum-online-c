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
#include <MetaData/Type.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
#define METADATA_TYPE_NAME_SIZE_DECL(TypeName) \
	ArrayInit(MetadataTypeName(TypeName), MetadataTypeSize(TypeName))

static const MetadataTypeSize MetadataTypeSizeInfo[METADATA_TYPE_DATA_SIZE] =
{
	METADATA_TYPE_NAME_SIZE_DECL(UINT8),
	METADATA_TYPE_NAME_SIZE_DECL(INT8),
	METADATA_TYPE_NAME_SIZE_DECL(UINT16),
	METADATA_TYPE_NAME_SIZE_DECL(INT16),
	METADATA_TYPE_NAME_SIZE_DECL(UINT32),
	METADATA_TYPE_NAME_SIZE_DECL(INT32),
	METADATA_TYPE_NAME_SIZE_DECL(UINT64),
	METADATA_TYPE_NAME_SIZE_DECL(INT64),
	METADATA_TYPE_NAME_SIZE_DECL(FLOAT),
	METADATA_TYPE_NAME_SIZE_DECL(DOUBLE),
	METADATA_TYPE_NAME_SIZE_DECL(STRING)
};

#undef METADATA_TYPE_NAME_SIZE_DECL

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Get size of type name
////////////////////////////////////////////////////////////
MetadataTypeSize MetadataTypeGetSize(MetadataTypeName TypeName)
{
	if (TypeName < METADATA_TYPE_DATA_SIZE)
	{
		return MetadataTypeSizeInfo[TypeName];
	}

	return METADATA_TYPE_SIZE_INVALID;
}
