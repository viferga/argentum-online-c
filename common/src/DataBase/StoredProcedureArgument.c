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
#include <Memory/General.h>
#include <DataBase/StoredProcedureArgument.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////
/// Return size of an argument type
/////////////////////////////////////////////////////////////
uinteger StoredProcedureArgumentSizeOf(enum StoredProcedureArgumentTypeId ArgumentTypeId)
{
	static uinteger ArgumentSizeOfMapping[STORED_PROCEDURE_COUNT] =
	{
		ArrayInit(STORED_PROCEDURE_TINY, sizeof(int8)),
		ArrayInit(STORED_PROCEDURE_SHORT, sizeof(int16)),
		ArrayInit(STORED_PROCEDURE_LONG, sizeof(int32)),
		ArrayInit(STORED_PROCEDURE_LONG_LONG, sizeof(int64)),
		ArrayInit(STORED_PROCEDURE_FLOAT, sizeof(float32)),
		ArrayInit(STORED_PROCEDURE_DOUBLE, sizeof(float64)),
		ArrayInit(STORED_PROCEDURE_DATE, sizeof(struct StoredProcedureArgumentDataStringType)),
		ArrayInit(STORED_PROCEDURE_TIME, sizeof(struct StoredProcedureArgumentDataStringType)),
		ArrayInit(STORED_PROCEDURE_STRING, sizeof(struct StoredProcedureArgumentDataStringType)),
		ArrayInit(STORED_PROCEDURE_BLOB, sizeof(struct StoredProcedureArgumentDataBlobType)),
		ArrayInit(STORED_PROCEDURE_NULL, UINTEGER_SUFFIX(0))
	};

	if (ArgumentTypeId < STORED_PROCEDURE_COUNT)
	{
		return ArgumentSizeOfMapping[ArgumentTypeId];
	}

	return UINTEGER_SUFFIX(0);
}

/////////////////////////////////////////////////////////////
/// Create stored procedure argument list
/////////////////////////////////////////////////////////////
void StoredProcedureArgumentCreate(struct StoredProcedureArgumentListType * Arguments, enum StoredProcedureArgumentPassing Passing, uinteger Size)
{
	if (Arguments)
	{
		Arguments->Passing = Passing;
		Arguments->Size = Size;

		if (Arguments->Size > 0)
		{
			Arguments->List = (struct StoredProcedureArgumentType *)MemoryAllocate(sizeof(struct StoredProcedureArgumentType) * Arguments->Size);

			if (Arguments->List)
			{
				uinteger i;

				for (i = 0; i < Arguments->Size; ++i)
				{
					Arguments->List[i].Type = STORED_PROCEDURE_INVALID;

					MemorySet(&Arguments->List[i].Data, 0, sizeof(union StoredProcedureArgumentDataType));
				}
			}
		}
		else
		{
			Arguments->List = NULL;
		}
	}
}

/////////////////////////////////////////////////////////////
/// Destroy stored procedure argument list
/////////////////////////////////////////////////////////////
void StoredProcedureArgumentDestroy(struct StoredProcedureArgumentListType * Arguments)
{
	if (Arguments)
	{
		if (Arguments->List)
		{
			MemoryDeallocate(Arguments->List);
		}

		Arguments->Passing = STORED_PROCEDURE_BY_NULL;
		Arguments->Size = UINTEGER_SUFFIX(0);
	}
}

/////////////////////////////////////////////////////////////
/// Set stored procedure argument list by reference
/////////////////////////////////////////////////////////////
void StoredProcedureArgumentSetRef(struct StoredProcedureArgumentListType * Arguments, uinteger Parameter, enum StoredProcedureArgumentTypeId Type, StoredProcedureArgumentDataRefType Data)
{
	if (Arguments && Arguments->List && Parameter < STORED_PROCEDURE_ARGUMENT_SIZE && Type < STORED_PROCEDURE_COUNT && Data)
	{
		// Binds to a predefined data
		Arguments->List[Parameter].Type = Type;
		Arguments->List[Parameter].Data.Ref = Data;
	}
}

/////////////////////////////////////////////////////////////
/// Set stored procedure argument list by value
/////////////////////////////////////////////////////////////
void StoredProcedureArgumentSetValue(struct StoredProcedureArgumentListType * Arguments, uinteger Parameter, enum StoredProcedureArgumentTypeId Type, StoredProcedureArgumentDataValueType * Data)
{
	if (Arguments && Arguments->List && Parameter < STORED_PROCEDURE_ARGUMENT_SIZE && Type < STORED_PROCEDURE_COUNT && Data)
	{
		// Copy to a internal value
		Arguments->List[Parameter].Type = Type;
		MemoryCopy(&Arguments->List[Parameter].Data.Value, Data, sizeof(StoredProcedureArgumentDataValueType));
	}
}

/////////////////////////////////////////////////////////////
/// Get stored procedure argument list by reference
/////////////////////////////////////////////////////////////
StoredProcedureArgumentDataRefType StoredProcedureArgumentGetRef(struct StoredProcedureArgumentListType * Arguments, uinteger Parameter, enum StoredProcedureArgumentTypeId Type)
{
	if (Arguments && Arguments->List && Parameter < STORED_PROCEDURE_ARGUMENT_SIZE)
	{
		// Type safety
		if (Arguments->List[Parameter].Type == Type)
		{
			// Return reference to binded data
			return Arguments->List[Parameter].Data.Ref;
		}
	}

	return NULL;
}

/////////////////////////////////////////////////////////////
/// Get stored procedure argument list by value
/////////////////////////////////////////////////////////////
StoredProcedureArgumentDataValueType * StoredProcedureArgumentGetValue(struct StoredProcedureArgumentListType * Arguments, uinteger Parameter, enum StoredProcedureArgumentTypeId Type)
{
	if (Arguments && Arguments->List && Parameter < STORED_PROCEDURE_ARGUMENT_SIZE && Type != STORED_PROCEDURE_NULL)
	{
		// Type safety
		if (Arguments->List[Parameter].Type == Type)
		{
			// Return reference to internal value data
			return &Arguments->List[Parameter].Data.Value;
		}
	}

	return NULL;
}

/////////////////////////////////////////////////////////////
/// Create builder for stored procedure argument list
/////////////////////////////////////////////////////////////
void StoredProcedureArgumentBuildCreate(struct StoredProcedureArgumentBuilder * Builder, struct StoredProcedureArgumentListType * Arguments)
{
	if (Builder)
	{
		// Initialize builder
		Builder->Arguments = Arguments;
		Builder->Count = UINTEGER_SUFFIX(0);
	}
}

/////////////////////////////////////////////////////////////
/// Build set callback for stored procedure argument list by ref
/////////////////////////////////////////////////////////////
struct StoredProcedureArgumentBuilder * StoredProcedureArgumentSetBuildRefCallback(struct StoredProcedureArgumentBuilder * Builder, enum StoredProcedureArgumentTypeId Type, StoredProcedureArgumentDataRefType Data)
{
	if (Builder)
	{
		if (Builder->Arguments && Builder->Count < Builder->Arguments->Size && Type < STORED_PROCEDURE_COUNT && Data)
		{
			// Set current argument
			StoredProcedureArgumentSetRef(Builder->Arguments, Builder->Count, Type, Data);

			// Increment current argument
			++Builder->Count;
		}

		return Builder;
	}

	return NULL;
}

/////////////////////////////////////////////////////////////
/// Build set callback for stored procedure argument list by val
/////////////////////////////////////////////////////////////
struct StoredProcedureArgumentBuilder * StoredProcedureArgumentSetBuildValueCallback(struct StoredProcedureArgumentBuilder * Builder, enum StoredProcedureArgumentTypeId Type, StoredProcedureArgumentDataValueType * Data)
{
	if (Builder)
	{
		if (Builder->Arguments && Builder->Count < Builder->Arguments->Size && Type < STORED_PROCEDURE_COUNT && Data)
		{
			// Set current argument
			StoredProcedureArgumentSetValue(Builder->Arguments, Builder->Count, Type, Data);

			// Increment current argument
			++Builder->Count;
		}

		return Builder;
	}

	return NULL;
}

/////////////////////////////////////////////////////////////
/// Build get callback for stored procedure argument list by ref
/////////////////////////////////////////////////////////////
struct StoredProcedureArgumentBuilder * StoredProcedureArgumentGetBuildRefCallback(struct StoredProcedureArgumentBuilder * Builder, enum StoredProcedureArgumentTypeId Type, StoredProcedureArgumentDataRefType * Data)
{
	if (Builder)
	{
		if (Builder->Arguments && Builder->Count < Builder->Arguments->Size && Type < STORED_PROCEDURE_COUNT && Data)
		{
			// Get current argument
			*Data = StoredProcedureArgumentGetRef(Builder->Arguments, Builder->Count, Type);

			// Increment current argument
			++Builder->Count;
		}

		return Builder;
	}

	return NULL;
}

/////////////////////////////////////////////////////////////
/// Build get callback for stored procedure argument list by val
/////////////////////////////////////////////////////////////
struct StoredProcedureArgumentBuilder * StoredProcedureArgumentGetBuildValueCallback(struct StoredProcedureArgumentBuilder * Builder, enum StoredProcedureArgumentTypeId Type, StoredProcedureArgumentDataValueType ** Data)
{
	if (Builder)
	{
		if (Builder->Arguments && Builder->Count < Builder->Arguments->Size && Type < STORED_PROCEDURE_COUNT && Data)
		{
			// Set current argument
			*Data = StoredProcedureArgumentGetValue(Builder->Arguments, Builder->Count, Type);

			// Increment current argument
			++Builder->Count;
		}

		return Builder;
	}

	return NULL;
}
