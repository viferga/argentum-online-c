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
#include <DataBase/MySQL/General.h>
#include <DataBase/StoredProcedure.h>
#include <DataBase/Query.h>
#include <DataBase/Default.h>

#include <Memory/General.h>

#include <System/IOHelper.h> // todo: remove this

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define STORED_PROCEDURE_PROTOTYPE_SIZE		UINTEGER_SUFFIX(0xFF)

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct StoredProcedureImplType
{
	MYSQL_STMT * Statement;
	MYSQL_BIND * Parameters;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////
/// Returns the implementation MySQL procedure type id
/////////////////////////////////////////////////////////////
enum enum_field_types StoredProcedureMySQLBufferType(enum StoredProcedureArgumentTypeId TypeId)
{
	static enum enum_field_types FieldTypesMapping[STORED_PROCEDURE_COUNT] =
	{
		ArrayInit(STORED_PROCEDURE_TINY, MYSQL_TYPE_TINY),
		ArrayInit(STORED_PROCEDURE_SHORT, MYSQL_TYPE_SHORT),
		ArrayInit(STORED_PROCEDURE_LONG, MYSQL_TYPE_LONG),
		ArrayInit(STORED_PROCEDURE_LONG_LONG, MYSQL_TYPE_LONGLONG),
		ArrayInit(STORED_PROCEDURE_FLOAT, MYSQL_TYPE_FLOAT),
		ArrayInit(STORED_PROCEDURE_DOUBLE, MYSQL_TYPE_DOUBLE),
		ArrayInit(STORED_PROCEDURE_DATE, MYSQL_TYPE_DATE),
		ArrayInit(STORED_PROCEDURE_TIME, MYSQL_TYPE_TIME),
		ArrayInit(STORED_PROCEDURE_STRING, MYSQL_TYPE_STRING),
		ArrayInit(STORED_PROCEDURE_BLOB, MYSQL_TYPE_BLOB),
		ArrayInit(STORED_PROCEDURE_NULL, MYSQL_TYPE_NULL)
	};

	if (TypeId < STORED_PROCEDURE_COUNT)
	{
		return FieldTypesMapping[TypeId];
	}

	return MYSQL_TYPE_NULL;
}

/////////////////////////////////////////////////////////////
/// Returns the procedure type id from MySQL implementation
/////////////////////////////////////////////////////////////
enum StoredProcedureArgumentTypeId StoredProcedureMySQLDataType(enum enum_field_types TypeId)
{
	// MySQL has no portable type enumeration, so it's not possible to implement
	// easily a lookup table, instead of that we leave the compiler to
	// optimize the switch into a lookup table in the compilation stage

	switch (TypeId)
	{
		case MYSQL_TYPE_TINY :
			return STORED_PROCEDURE_TINY;

		case MYSQL_TYPE_SHORT :
			return STORED_PROCEDURE_SHORT;

		case MYSQL_TYPE_LONG :
			return STORED_PROCEDURE_LONG;

		case MYSQL_TYPE_LONGLONG :
			return STORED_PROCEDURE_LONG_LONG;

		case MYSQL_TYPE_FLOAT :
			return STORED_PROCEDURE_FLOAT;

		case MYSQL_TYPE_DOUBLE :
			return STORED_PROCEDURE_DOUBLE;

		case MYSQL_TYPE_DATE :
			return STORED_PROCEDURE_DATE;

		case MYSQL_TYPE_TIME :
			return STORED_PROCEDURE_TIME;

		case MYSQL_TYPE_STRING :
			return STORED_PROCEDURE_STRING;

		case MYSQL_TYPE_BLOB :
			return STORED_PROCEDURE_BLOB;

		case MYSQL_TYPE_NULL :
			return STORED_PROCEDURE_NULL;

        default :
			return STORED_PROCEDURE_NULL;
	}

	return STORED_PROCEDURE_NULL;
}

/////////////////////////////////////////////////////////////
/// Generates the implementation MySQL procedure call args
/////////////////////////////////////////////////////////////
void StoredProcedureMySQLGeneratePrototypeArgs(uinteger ArgCount, char * PrototypeArgs, uinteger PrototypeSize)
{
	if (PrototypeArgs && PrototypeSize > 0)
	{
		if (ArgCount > 0)
		{
			uinteger Arg, Iterator;

			for (Arg = 0, Iterator = 0; Arg < ArgCount && Iterator < PrototypeSize; ++ArgCount, Iterator += 3)
			{
				PrototypeArgs[Iterator] = '?';
				PrototypeArgs[Iterator + 1] = ',';
				PrototypeArgs[Iterator + 2] = ' ';
			}

			PrototypeArgs[Iterator - 2] = NULLCHAR;
		}
		else
		{
			PrototypeArgs[0] = NULLCHAR;
		}
	}
}

/////////////////////////////////////////////////////////////
/// Generates the implementation MySQL procedure call proto
/////////////////////////////////////////////////////////////
void StoredProcedureMySQLGeneratePrototypeCall(const char * Name, uinteger ArgCount, char * Prototype, uinteger PrototypeSize, uinteger * PrototypeLength)
{
	if (Name && Prototype && PrototypeLength)
	{
		char PrototypeArguments[STORED_PROCEDURE_PROTOTYPE_SIZE];

		// Generate prototype arguments
		StoredProcedureMySQLGeneratePrototypeArgs(ArgCount, PrototypeArguments, PrototypeSize);

		// Format the prototype
		sprintf(Prototype, "CALL %s(%s)", Name, PrototypeArguments);

		// Retreive the prototype length
		*PrototypeLength = strlen(Prototype);
	}
}

/////////////////////////////////////////////////////////////
/// Initialize the implementation MySQL procedure call args
/////////////////////////////////////////////////////////////
void StoredProcedureInitializeMySQLArgs(MYSQL_BIND * Parameters, uinteger ParameterSize)
{
	if (Parameters)
	{
		MemorySet(Parameters, 0, sizeof(MYSQL_BIND) * ParameterSize);
	}
}

/////////////////////////////////////////////////////////////
/// Prints implementation MySQL procedure call error if any
/////////////////////////////////////////////////////////////
void StoredProcedureMySQLError(MYSQL_STMT * Statement, const char * Tag)
{
	if (Statement && Tag)
	{
		MessageError("StoredProcedure",
			"Error produced in %s - Description: %s [ID: %d]",
			Tag, mysql_stmt_error(Statement), mysql_stmt_errno(Statement));
	}
}

/////////////////////////////////////////////////////////////
/// Create a procedure call to the database
/////////////////////////////////////////////////////////////
bool StoredProcedureCreate(const char * Prototype, const char * Body)
{
	// Create procedure call by its prototype and body
	void * Result = Query(
		"CREATE PROCEDURE %s "
		"BEGIN"
		" "
		"%s"
		" "
		"END",
		Prototype, Body);

	if (Result)
	{
		// Release the query
		QueryRelease(Result);

		return true;
	}

	return false;
}

/////////////////////////////////////////////////////////////
/// Destroy a procedure call to the database
/////////////////////////////////////////////////////////////
bool StoredProcedureDestroy(const char * Name)
{
	// Drop procedure call by name
	void * Result = Query("DROP PROCEDURE IF EXISTS %s", Name);

	if (Result)
	{
		// Release the query
		QueryRelease(Result);

		return true;
	}

	return false;
}

/////////////////////////////////////////////////////////////
/// Prepares a procedure call to the database
/////////////////////////////////////////////////////////////
bool StoredProcedurePrepare(struct StoredProcedureType * StoredProcedure)
{
	if (StoredProcedure && StoredProcedure->Impl && StoredProcedure->Impl->Statement)
	{
		char Prototype[STORED_PROCEDURE_PROTOTYPE_SIZE];
		uinteger PrototypeLength = 0;

		// Generate prototype name
		StoredProcedureMySQLGeneratePrototypeCall(
			StoredProcedure->Name,
			StoredProcedure->Prototype.Size,
			Prototype,
			STORED_PROCEDURE_PROTOTYPE_SIZE,
			&PrototypeLength);

		// Prepare the MySQL stored procedure call
		if (PrototypeLength > 0)
		{
			if (mysql_stmt_prepare(StoredProcedure->Impl->Statement, Prototype, PrototypeLength))
			{
				// Show error
				StoredProcedureMySQLError(StoredProcedure->Impl->Statement, "StoredProcedurePrepare");

				return false;
			}

			return true;
		}
	}

	return false;
}

/////////////////////////////////////////////////////////////
/// Initialize and prepare a stored procedure call
/////////////////////////////////////////////////////////////
bool StoredProcedureInitialize(struct StoredProcedureType * StoredProcedure, const char * Name, uinteger ArgumentCount, StoredProcedureFetchCallback Fetch)
{
	struct DataBase * DB = DataBaseGetDefault();

	if (DB && DB->Connection)
	{
		MYSQL_STMT * Statement = mysql_stmt_init((MYSQL *)DB->Connection);

		// Initialize stored procedure properties
		StoredProcedure->Name = Name;
		StoredProcedure->Fetch = Fetch;

		// Initialize argument list
		StoredProcedureArgumentCreate(&StoredProcedure->Prototype, STORED_PROCEDURE_BY_REFERENCE, ArgumentCount);

		// Initialize result set
		StoredProcedure->Result = VectorNewT(struct StoredProcedureArgumentListType);

		if (Statement)
		{
			// Create stored procedure implementation
			StoredProcedure->Impl = (struct StoredProcedureImplType *)MemoryAllocate(sizeof(struct StoredProcedureImplType));

			if (StoredProcedure->Impl)
			{
				// Initialize implementation
				StoredProcedure->Impl->Statement = Statement;

				// Initialize implementation arguments
				StoredProcedure->Impl->Parameters = NULL;

				if (StoredProcedure->Prototype.Size > 0)
				{
					StoredProcedure->Impl->Parameters = (MYSQL_BIND *)MemoryAllocate(sizeof(MYSQL_BIND) * StoredProcedure->Prototype.Size);

					if (StoredProcedure->Impl->Parameters)
					{
						// Initialize arguments
						StoredProcedureInitializeMySQLArgs(StoredProcedure->Impl->Parameters, StoredProcedure->Prototype.Size);
					}
				}

				return true;
			}
			else
			{
				// Clear stored procedure
				mysql_stmt_close(Statement);
			}
		}
	}

	return false;
}

/////////////////////////////////////////////////////////////
/// Binds parameters to a procedure call
/////////////////////////////////////////////////////////////
bool StoredProcedureBind(struct StoredProcedureType * StoredProcedure)
{
	if (StoredProcedure && StoredProcedure->Impl && StoredProcedure->Impl->Statement)
	{
		if (StoredProcedure->Prototype.List)
		{
			uinteger i;

			// Convert parameters to MySQL implementation
			for (i = 0; i < StoredProcedure->Prototype.Size; ++i)
			{
				enum StoredProcedureArgumentTypeId Type = StoredProcedure->Prototype.List[i].Type;
				StoredProcedureArgumentDataRefType Reference = StoredProcedure->Prototype.List[i].Data.Ref;

				if (Type < STORED_PROCEDURE_COUNT && Reference != NULL)
				{
					StoredProcedure->Impl->Parameters[i].buffer_type = StoredProcedureMySQLBufferType(Type);
					StoredProcedure->Impl->Parameters[i].buffer = (void *)Reference;

					// TODO: make a function for retrieving sizes?
					StoredProcedure->Impl->Parameters[i].buffer_length = (Type == STORED_PROCEDURE_STRING) ? STORED_PROCEDURE_ARGUMENT_STRING_SIZE : UINTEGER_SUFFIX(0);
				}
			}

			// Bind MySQL implementation parameters
			if (mysql_stmt_bind_param(StoredProcedure->Impl->Statement, StoredProcedure->Impl->Parameters))
			{
				// Show error if any
				StoredProcedureMySQLError(StoredProcedure->Impl->Statement, "StoredProcedureBind");

				return false;
			}
		}
		else
		{
			// TODO: what happens if stored procedure has no arguments?
		}

		return true;
	}

	return false;
}

/////////////////////////////////////////////////////////////
/// Retrieves the result set of a stored procedure call
/////////////////////////////////////////////////////////////
void StoredProcedureRetrieve(struct StoredProcedureType * StoredProcedure)
{
	if (StoredProcedure && StoredProcedure->Impl && StoredProcedure->Impl->Statement)
	{
		do
		{
			// Retreive the number of fields in the set
			uinteger FieldSize = mysql_stmt_field_count(StoredProcedure->Impl->Statement);

			if (FieldSize > 0)
			{
				MYSQL_RES * ResultMetaData = mysql_stmt_result_metadata(StoredProcedure->Impl->Statement);

				if (ResultMetaData != NULL)
				{
					// Retreive
					MYSQL_FIELD * Fields = mysql_fetch_fields(ResultMetaData);

					if (Fields)
					{
						MYSQL_BIND * Result = (MYSQL_BIND *)MemoryAllocate(sizeof(MYSQL_BIND) * FieldSize);

						if (Result)
						{
							struct StoredProcedureArgumentListType * Arguments;

							// Initialize parameters
							StoredProcedureInitializeMySQLArgs(Result, FieldSize);

							// Create a new argument list
							VectorPushBackEmpty(StoredProcedure->Result);

							// Get argument list
							Arguments = (struct StoredProcedureArgumentListType *)VectorBack(StoredProcedure->Result);

							if (Arguments)
							{
								uinteger i;

								// Initialize argument list
								StoredProcedureArgumentCreate(Arguments, STORED_PROCEDURE_BY_VALUE, FieldSize);

								// Set up and bind result set output buffers
								for (i = 0; i < FieldSize; ++i)
								{
									// Set current parameter type in argument
									Arguments->List[i].Type = StoredProcedureMySQLDataType(Fields[i].type);

									// Bind result field
									Result[i].buffer_type = Fields[i].type;
									Result[i].buffer = StoredProcedureArgumentGetValue(Arguments, i, Arguments->List[i].Type);
									Result[i].buffer_length = StoredProcedureArgumentSizeOf(Arguments->List[i].Type);
								}
							}

							// Bind result set
							if (mysql_stmt_bind_result(StoredProcedure->Impl->Statement, Result))
							{
								// Show error if any
								StoredProcedureMySQLError(StoredProcedure->Impl->Statement, "StoredProcedureRetrieve");

								// Clear result set
								MemoryDeallocate(Result);

								return;
							}

							// Fetch result
							while (mysql_stmt_fetch(StoredProcedure->Impl->Statement) == 0)
							{
								uinteger i;

								for (i = 0; i < FieldSize; ++i)
								{
									StoredProcedureArgumentDataValueType * Value = StoredProcedureArgumentGetValue(Arguments, i, Arguments->List[i].Type);

									// ...
								}
							}

							// Release result set parameters
							MemoryDeallocate(Result);
						}
					}

					// Release metadata
					mysql_free_result(ResultMetaData);
				}
			}

		} while (0); //(mysql_stmt_next_result(StoredProcedure->Impl->Statement) > 0);
	}
}

/////////////////////////////////////////////////////////////
/// Executes a stored procedure call to the database
/////////////////////////////////////////////////////////////
bool StoredProcedureCall(struct StoredProcedureType * StoredProcedure)
{
	if (StoredProcedure)
	{
		// Bind stored procedure parameters
		if (StoredProcedureBind(StoredProcedure))
		{
			// Execute stored procedure call
			if (mysql_stmt_execute(StoredProcedure->Impl->Statement))
			{
				// Show error if any
				StoredProcedureMySQLError(StoredProcedure->Impl->Statement, "StoredProcedureCall");

				return false;
			}

			return true;
		}
	}

	return false;
}

/////////////////////////////////////////////////////////////
/// Release a stored procedure call
/////////////////////////////////////////////////////////////
void StoredProcedureRelease(struct StoredProcedureType * StoredProcedure)
{
	if (StoredProcedure)
	{
		// Destroy implementation stored procedure
		if (StoredProcedure->Impl)
		{
			if (StoredProcedure->Impl->Statement)
			{
				// Clear stored procedure
				mysql_stmt_close(StoredProcedure->Impl->Statement);
			}

			// Clear implementation argument list
			if (StoredProcedure->Impl->Parameters)
			{
				MemoryDeallocate(StoredProcedure->Impl->Parameters);
			}

			// Clear implementation
			MemoryDeallocate(StoredProcedure->Impl);
		}

		// Clear prototype argument list
		StoredProcedureArgumentDestroy(&StoredProcedure->Prototype);

		// Clear result set
		if (StoredProcedure->Result)
		{
			if (VectorSize(StoredProcedure->Result) > UINTEGER_SUFFIX(0))
			{
				uinteger i;

				for (i = 0; i < VectorSize(StoredProcedure->Result); ++i)
				{
					struct StoredProcedureArgumentListType * Set = (struct StoredProcedureArgumentListType *)VectorAt(StoredProcedure->Result, i);

					// Destroy argument list set
					StoredProcedureArgumentDestroy(Set);
				}
			}

			// Destroy vector
			VectorDestroy(StoredProcedure->Result);
		}

		// Reset stored procedure properties
		StoredProcedure->Fetch = NULL;
		StoredProcedure->Name = NULL;
	}
}
