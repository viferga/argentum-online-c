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

#ifndef DATABASE_STORED_PROCEDURE_H
#define DATABASE_STORED_PROCEDURE_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <DataBase/Connector.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define STORED_PROCEDURE_ARGUMENT_SIZE	0x10

////////////////////////////////////////////////////////////
// Enumerations
////////////////////////////////////////////////////////////
enum StoredProcedureTypeId
{
	STORED_PROCEDURE_TINY		= 0x00,
	STORED_PROCEDURE_SHORT		= 0x01,
	STORED_PROCEDURE_LONG		= 0x02,
	STORED_PROCEDURE_LONG_LONG	= 0x03,
	STORED_PROCEDURE_FLOAT		= 0x04,
	STORED_PROCEDURE_DOUBLE		= 0x05,
	STORED_PROCEDURE_DATE		= 0x06,
	STORED_PROCEDURE_TIME		= 0x07,
	STORED_PROCEDURE_STRING		= 0x08,
	STORED_PROCEDURE_BLOB		= 0x09,
	STORED_PROCEDURE_NULL		= 0x0A,

	STORED_PROCEDURE_COUNT
};

////////////////////////////////////////////////////////////
// Type definitions
////////////////////////////////////////////////////////////
typedef void * StoredProcedureArgumentDataType;

////////////////////////////////////////////////////////////
// Forward declarations
////////////////////////////////////////////////////////////
struct StoredProcedureImplType;

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct StoredProcedureArgumentType
{
	enum StoredProcedureTypeId		Type;	//< Type id
	StoredProcedureArgumentDataType	Data;	//< Data type
};

/*
struct StoredProcedureType
{
	struct StoredProcedureArgumentType	Args[STORED_PROCEDURE_ARGUMENT_SIZE];
	struct StoredProcedureImplType *	Impl;
};
*/

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////
/// Create a procedure call to the database
/////////////////////////////////////////////////////////////
bool StoredProcedureCreate(char * Prototype, char * Body);

/////////////////////////////////////////////////////////////
/// Destroy a procedure call to the database
/////////////////////////////////////////////////////////////
bool StoredProcedureDestroy(char * Name);

/////////////////////////////////////////////////////////////
/// Makes a query to the database
/////////////////////////////////////////////////////////////
void * StoredProcedureCall(char * Name, struct StoredProcedureArgumentType * Params, uinteger Count);

#endif // DATABASE_STORED_PROCEDURE_H
