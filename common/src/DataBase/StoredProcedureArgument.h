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

#ifndef DATABASE_STORED_PROCEDURE_ARGUMENT_H
#define DATABASE_STORED_PROCEDURE_ARGUMENT_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Portability/Type.h>
#include <Preprocessor/For.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define STORED_PROCEDURE_ARGUMENT_SIZE			UINTEGER_SUFFIX(0xFF)
#define STORED_PROCEDURE_ARGUMENT_STRING_SIZE	UINTEGER_SUFFIX(0xFF)

////////////////////////////////////////////////////////////
// Enumerations
////////////////////////////////////////////////////////////
enum StoredProcedureArgumentPassing
{
	STORED_PROCEDURE_BY_VALUE		= 0x00,
	STORED_PROCEDURE_BY_REFERENCE	= 0x01,
	STORED_PROCEDURE_BY_NULL		= 0x02
};

enum StoredProcedureArgumentTypeId
{
	STORED_PROCEDURE_TINY			= 0x00,
	STORED_PROCEDURE_SHORT			= 0x01,
	STORED_PROCEDURE_LONG			= 0x02,
	STORED_PROCEDURE_LONG_LONG		= 0x03,
	STORED_PROCEDURE_FLOAT			= 0x04,
	STORED_PROCEDURE_DOUBLE			= 0x05,
	STORED_PROCEDURE_DATE			= 0x06,
	STORED_PROCEDURE_TIME			= 0x07,
	STORED_PROCEDURE_STRING			= 0x08,
	STORED_PROCEDURE_BLOB			= 0x09,
	STORED_PROCEDURE_NULL			= 0x0A,

	STORED_PROCEDURE_COUNT,

	STORED_PROCEDURE_INVALID
};

////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Callback implementation of an argument list by tuples (get val)
////////////////////////////////////////////////////////////
#define StoredProcedureArgumentBuildCallbackValueSetImpl(Builder, Type, Data) \
	do \
	{ \
		union StoredProcedureArgumentDataValueType Value; \
		\
		StoredProcedureArgumentValueSet(&Value, Data, Type); \
		\
		StoredProcedureArgumentBuildCallbackValue(Builder, Type, &Value); \
		\
	} while (0);

////////////////////////////////////////////////////////////
/// Callback implementation of an argument list by tuples (get val)
////////////////////////////////////////////////////////////
#define StoredProcedureArgumentBuildCallbackValueGetImpl(Builder, Type, Data) \
	do \
	{ \
		union StoredProcedureArgumentDataValueType Value; \
		\
		StoredProcedureArgumentValueSet(&Value, Data, Type); \
		\
		StoredProcedureArgumentBuildCallbackValue(Builder, Type, &Value); \
		\
	} while (0);

////////////////////////////////////////////////////////////
/// Callback implementation of an argument list by tuples (ref)
////////////////////////////////////////////////////////////
#define StoredProcedureArgumentBuildCallbackRefImpl(Builder, Type, Data) \
	StoredProcedureArgumentBuildCallbackRef(Builder, Type, (StoredProcedureArgumentDataRefType)(Data));




////////////////////////////////////////////////////////////
/// Implementation to construct an argument list by tuples
////////////////////////////////////////////////////////////
#define StoredProcedureArgumentBuildRefImpl(Builder, ...) \
	PREPROCESSOR_FOR_EACH_TUPLE_PREPEND(StoredProcedureArgumentBuildCallbackRefImpl, &Builder, __VA_ARGS__)

////////////////////////////////////////////////////////////
/// Macro for construct an argument list by tuples (ref)
///
/// StoredProcedureArgumentBuildRef(ArgumentList,
///		(STORED_PROCEDURE_FLOAT, &MyFloat),
///		(STORED_PROCEDURE_LONG, &MyLong));
///
////////////////////////////////////////////////////////////
#define StoredProcedureArgumentBuildRef(Arguments, ...) \
	do \
	{ \
		struct StoredProcedureArgumentBuilder Builder; \
		\
		StoredProcedureArgumentBuildCreate(&Builder, Arguments); \
		\
		StoredProcedureArgumentBuildRefImpl(Builder, __VA_ARGS__) \
		\
	} while (0)

////////////////////////////////////////////////////////////
// Forward declarations
////////////////////////////////////////////////////////////
union StoredProcedureArgumentDataValueType;

////////////////////////////////////////////////////////////
// Type definitions
////////////////////////////////////////////////////////////
typedef void * StoredProcedureArgumentDataRefType;
typedef union StoredProcedureArgumentDataValueType StoredProcedureArgumentDataValueType;

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
union StoredProcedureArgumentDataValueType
{
	int8	Tiny;
	int16	Short;
	int32	Long;
	int64	LongLong;
	float32	Float;
	float64	Double;

	struct
	{
		char * Ptr;
		uinteger Length;
	} String;

	struct
	{
		int8 *	Ptr;
		uinteger Size;
	} Blob;
};

union StoredProcedureArgumentDataType
{
	StoredProcedureArgumentDataValueType		Value;			//< Data type value
	StoredProcedureArgumentDataRefType			Ref;			//< Data type pointer
};

struct StoredProcedureArgumentType
{
	enum StoredProcedureTypeId					Type;			//< Type id
	union StoredProcedureArgumentDataType		Data;			//< Data representation
};

struct StoredProcedureArgumentListType
{
	struct StoredProcedureArgumentType *		List;			//< Argument list pointer
	enum StoredProcedureArgumentPassing			Passing;		//< Argument passing mechanism for all argument list
	uinteger									Size;			//< Argument size
};

struct StoredProcedureArgumentBuilder
{
	struct StoredProcedureArgumentListType *	Arguments;		//< Argument list pointer
	uinteger									Count;			//< Argument count iterator
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////
/// Create stored procedure argument list
/////////////////////////////////////////////////////////////
void StoredProcedureArgumentCreate(struct StoredProcedureArgumentListType * Arguments, enum StoredProcedureArgumentPassing Passing, uinteger Size);

/////////////////////////////////////////////////////////////
/// Destroy stored procedure argument list
/////////////////////////////////////////////////////////////
void StoredProcedureArgumentDestroy(struct StoredProcedureArgumentListType * Arguments);

/////////////////////////////////////////////////////////////
/// Set stored procedure argument list by reference
/////////////////////////////////////////////////////////////
void StoredProcedureArgumentSetRef(struct StoredProcedureArgumentListType * Arguments, uinteger Parameter, enum StoredProcedureTypeId Type, StoredProcedureArgumentDataRefType Data);

/////////////////////////////////////////////////////////////
/// Set stored procedure argument list by value
/////////////////////////////////////////////////////////////
void StoredProcedureArgumentSetValue(struct StoredProcedureArgumentListType * Arguments, uinteger Parameter, enum StoredProcedureTypeId Type, StoredProcedureArgumentDataValueType * Data);

/////////////////////////////////////////////////////////////
/// Get stored procedure argument list by reference
/////////////////////////////////////////////////////////////
StoredProcedureArgumentDataRefType StoredProcedureArgumentGetRef(struct StoredProcedureArgumentListType * Arguments, uinteger Parameter, enum StoredProcedureTypeId Type);

/////////////////////////////////////////////////////////////
/// Get stored procedure argument list by value
/////////////////////////////////////////////////////////////
StoredProcedureArgumentDataValueType * StoredProcedureArgumentGetValue(struct StoredProcedureArgumentListType * Arguments, uinteger Parameter, enum StoredProcedureTypeId Type);

/////////////////////////////////////////////////////////////
/// Create builder for stored procedure argument list
/////////////////////////////////////////////////////////////
void StoredProcedureArgumentBuildCreate(struct StoredProcedureArgumentBuilder * Builder, struct StoredProcedureArgumentListType * Arguments);

/////////////////////////////////////////////////////////////
/// Build callback for stored procedure argument list by ref
/////////////////////////////////////////////////////////////
struct StoredProcedureArgumentBuilder * StoredProcedureArgumentBuildCallbackRef(struct StoredProcedureArgumentBuilder * Builder, enum StoredProcedureTypeId Type, StoredProcedureArgumentDataRefType Data);

/////////////////////////////////////////////////////////////
/// Build callback for stored procedure argument list by val
/////////////////////////////////////////////////////////////
struct StoredProcedureArgumentBuilder * StoredProcedureArgumentBuildCallbackValue(struct StoredProcedureArgumentBuilder * Builder, enum StoredProcedureTypeId Type, StoredProcedureArgumentDataValueType * Data);

#endif // DATABASE_STORED_PROCEDURE_ARGUMENT_H
