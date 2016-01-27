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
#include <DataBase/StoredProcedure.h>
#include <DataBase/Query.h>
#include <DataBase/MySQL/General.h>
#include <DataBase/Default.h>

#include <Memory/General.h>

#include <System/IOHelper.h> // todo: remove this

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define STORED_PROCEDURE_PROTOTYPE_SIZE		0xFF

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
enum enum_field_types StoredProcedureMySQLBufferType(enum StoredProcedureTypeId TypeId)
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
void StoredProcedureMySQLGeneratePrototypeCall(char * Name, uinteger ArgCount, char * Prototype, uinteger PrototypeSize, uinteger * PrototypeLength)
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
		MemorySet(Parameters, 0, sizeof(MYSQL_BIND)* ParameterSize);
	}
}

/////////////////////////////////////////////////////////////
/// Prints implementation MySQL procedure call error if any
/////////////////////////////////////////////////////////////
void StoredProcedureMySQLError(MYSQL_STMT * Statement, char * Tag)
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
bool StoredProcedureCreate(char * Prototype, char * Body)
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
bool StoredProcedureDestroy(char * Name)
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
			StoredProcedure->Prototype.Count,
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
bool StoredProcedureInitialize(struct StoredProcedureType * StoredProcedure, char * Name, uinteger ArgumentCount, StoredProcedureFetchCallback Fetch)
{
	struct DataBase * DB = DataBaseGetDefault();

	if (DB && DB->Connection)
	{
		MYSQL_STMT * Statement = mysql_stmt_init((MYSQL *)DB->Connection);

		// Initialize stored procedure properties
		StoredProcedure->Name = Name;
		StoredProcedure->Fetch = Fetch;

		// Initialize argument list
		StoredProcedure->Prototype.Count = ArgumentCount;
		StoredProcedure->Prototype.Arguments = NULL;

		if (ArgumentCount > 0)
		{
			StoredProcedure->Prototype.Arguments = (struct StoredProcedureArgumentType *)MemoryAllocate(sizeof(struct StoredProcedureImplType) * StoredProcedure->Prototype.Count);

			if (StoredProcedure->Prototype.Arguments)
			{
				// Initialize arguments
				StoredProcedureArgumentInitialize(StoredProcedure->Prototype.Arguments, StoredProcedure->Prototype.Count);
			}
		}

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

				if (StoredProcedure->Prototype.Count > 0)
				{
					StoredProcedure->Impl->Parameters = (MYSQL_BIND *)MemoryAllocate(sizeof(MYSQL_BIND) * StoredProcedure->Prototype.Count);

					if (StoredProcedure->Impl->Parameters)
					{
						// Initialize arguments
						StoredProcedureInitializeMySQLArgs(StoredProcedure->Impl->Parameters, StoredProcedure->Prototype.Count);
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
		uinteger i;

		// Convert parameters to MySQL implementation
		for (i = 0; i < StoredProcedure->Prototype.Count; ++i)
		{
			if (StoredProcedure->Prototype.Arguments[i].Type < STORED_PROCEDURE_COUNT && StoredProcedure->Prototype.Arguments[i].Data != NULL)
			{
				enum StoredProcedureTypeId Type = StoredProcedure->Prototype.Arguments[i].Type;

				StoredProcedure->Impl->Parameters[i].buffer_type = StoredProcedureMySQLBufferType(Type);
				StoredProcedure->Impl->Parameters[i].buffer = StoredProcedure->Prototype.Arguments[i].Data;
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

					}

					/*
					   fields = mysql_fetch_fields(rs_metadata);

						rs_bind = (MYSQL_BIND *) malloc(sizeof (MYSQL_BIND) * num_fields);
						if (!rs_bind)
						{
						  printf("Cannot allocate output buffers\n");
						  exit(1);
						}
						memset(rs_bind, 0, sizeof (MYSQL_BIND) * num_fields);

						// set up and bind result set output buffers
					for (i = 0; i < num_fields; ++i)
					{
						rs_bind[i].buffer_type = fields[i].type;
						rs_bind[i].is_null = &is_null[i];

						switch (fields[i].type)
						{
						case MYSQL_TYPE_LONG:
							rs_bind[i].buffer = (char *)&(int_data[i]);
							rs_bind[i].buffer_length = sizeof (int_data);
							break;

						default:
							fprintf(stderr, "ERROR: unexpected type: %d.\n", fields[i].type);
							exit(1);
						}
					}

					status = mysql_stmt_bind_result(stmt, rs_bind);
					test_stmt_error(stmt, status);

					*/
				}
			}

		} while (mysql_stmt_next_result(StoredProcedure->Impl->Statement) > 0);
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

		// Clear argument list
		if (StoredProcedure->Prototype.Arguments)
		{
			MemoryDeallocate(StoredProcedure->Prototype.Arguments);
		}

		// Reset stored procedure properties
		StoredProcedure->Prototype.Count = UINTEGER_SUFFIX(0);
		StoredProcedure->Name = NULL;
	}
}

/*
{
    struct DataBase * DB = DataBaseGetDefault();

	// Check if the database is avaible
	if (DB && DB->Connection)
	{
        MYSQL_STMT * stmt;

		MYSQL_BIND * Param = malloc(sizeof(MYSQL_BIND)* Count);

        unsigned int i;
        for (i=0; i < ParamsCount; ++i)
        {
			Param[i].buffer_type = StoredProcedureMySQLBufferType(Params[i].BufferType);
            Param[i].buffer = Params[i].Data;
            Param[i].length = 0;
            Param[i].is_null = 0;
        }

		// Check if the connection is active
		if (mysql_ping((MYSQL*)DB->Connection))
		{
			// Show error
			MessageError("Query",
						 "Error: The program couldn't make a query. %s. Trying to reconnect",
						 mysql_error((MYSQL*)DB->Connection));

			// Reconnect
			DataBaseReconnect();

			return NULL;
		}


		// Initialize and prepare CALL statement with parameter placeholders
		stmt = mysql_stmt_init((MYSQL*)DB->Connection);
		if (!stmt)
		{
			MessageError("Query",
						 "Error: The program couldn't initialize a prepared call. %s. Trying to reconnect",
						 mysql_error((MYSQL*)DB->Connection));

			return NULL;
		}

        char ParamToString[0xFF];
		for (i=0 ; i < ParamsCount; i=+2)
		{
			ParamToString[i] = '?';
			ParamToString[i + 1] = ',';
		}

		// Strip out the last comma
		int len = strlen(ParamToString);
		ParamToString[len - 1] = '\0';

        char CallString[0xFF];

        // Prepare the call string
		sprintf(CallString, "CALL %s(%s)", Name, ParamToString);

		// Get the length of the call string
		int CallStringLength = strlen(CallString);

        // Prepare the statement call
        if (mysql_stmt_prepare(stmt, CallString, CallStringLength))
		{
			MessageError("Query",
						 "Error: The program couldn't prepare a prepared call. %s.",
						  mysql_stmt_error(stmt), mysql_stmt_errno(stmt));

			return NULL;
		}

        // Bind params
        if (mysql_stmt_bind_param(stmt, Param))
		{
			MessageError("Query",
						 "Error: The program couldn't bind params of a prepared call. %s.",
						  mysql_stmt_error(stmt), mysql_stmt_errno(stmt));

			return NULL;
		}

        // Execute prepared statement procedure
        if (mysql_stmt_execute(stmt))
		{
			MessageError("Query",
						 "Error: The program failed to execute a prepared call. %s.",
						  mysql_stmt_error(stmt), mysql_stmt_errno(stmt));

			return NULL;
		}


        my_bool is_null[3];     //< Output value nullability
        int int_data[3];        //< Output values
        int status;             //< Retrieves the status of an action

		// Return result sets here
        do {
            int i;
            int num_fields;       // Number of columns in result
            MYSQL_FIELD *fields;  // For result set metadata
            MYSQL_BIND *rs_bind;  // For output buffers

            // The column count is > 0 if there is a result set
            // 0 if the result is only the final status packet
            num_fields = mysql_stmt_field_count(stmt);

            if (num_fields > 0)
            {
                // There is a result set to fetch
                printf("Number of columns in result: %d\n", (int) num_fields);


                // What kind of result set is this?
                printf("Data: ");
                if(SERVER_PS_OUT_PARAMS){
                    printf("this result set contains OUT/INOUT parameters\n");
                }
                else
                {
                    printf("this result set is produced by the procedure\n");
                }


                MYSQL_RES *rs_metadata = mysql_stmt_result_metadata(stmt);

                if (rs_metadata == NULL)
                {
                    MessageError("Query",
                    "Error: The program failed to retrieve response metadata from a prepared call.",
                    mysql_stmt_error(stmt), mysql_stmt_errno(stmt));

                    return NULL;
                }

                fields = mysql_fetch_fields(rs_metadata);

                rs_bind = (MYSQL_BIND *) malloc(sizeof (MYSQL_BIND) * num_fields);

                if (!rs_bind)
                {
                    MessageError("Query",
                    "Error: The program failed to allocate output buffers from a prepared call.");

                    return NULL;
                }

                memset(rs_bind, 0, sizeof (MYSQL_BIND) * num_fields);

                // Set up and bind result set output buffers
                for (i = 0; i < num_fields; ++i)
                {
                    rs_bind[i].buffer_type = fields[i].type;
                    rs_bind[i].is_null = &is_null[i];

                    switch (fields[i].type)
                    {
                    case MYSQL_TYPE_LONG:
                        rs_bind[i].buffer = (char *) &(int_data[i]);
                        rs_bind[i].buffer_length = sizeof (int_data);
                        break;

                    default:
                        MessageError("Query",
                        "Error: The program failed to get the type from a prepared call. %d.",
                        fields[i].type);

                        return NULL;
                    }
                }


                if (mysql_stmt_bind_result(stmt, rs_bind))
                {
                    MessageError("Query",
                    "Error: The program failed to bind the result of a prepared call. %s.",
                    mysql_stmt_error(stmt), mysql_stmt_errno(stmt));

                    return NULL;
                }

                // Fetch and display result set rows
                while (1)
                {
                    status = mysql_stmt_fetch(stmt);

                    if (status == 1 || status == MYSQL_NO_DATA)
                        break;

                    for (i = 0; i < num_fields; ++i)
                    {
                        switch (rs_bind[i].buffer_type)
                        {
                        case MYSQL_TYPE_LONG:
                            if (*rs_bind[i].is_null)
                                printf(" val[%d] = NULL;", i);
                            else
                                printf(" val[%d] = %ld;",
                                       i, (long) *((int *) rs_bind[i].buffer));
                            break;

                        default:
                            printf("  unexpected type (%d)\n",
                                   rs_bind[i].buffer_type);
                        }
                    }
                    printf("\n");
                }

                // Free the medatada
                mysql_free_result(rs_metadata);

                // Free output buffers
                free(rs_bind);
            }
            else
            {
                // No columns = final status packet
                printf("End of procedure output\n");
            }

            // More results? -1 = no, >0 = error, 0 = yes (keep looking)
            if (mysql_stmt_next_result(stmt) > 0)
            {
                MessageError("Query",
                "Error: The program couldn't prepare a prepared call. %s.",
                mysql_stmt_error(stmt), mysql_stmt_errno(stmt));

                return NULL;
            }

        }
        while (status == 0);


        // Close stmt
        mysql_stmt_close(stmt);
	}

	// Show error
	MessageError("Query", "Error: %s", mysql_error((MYSQL*)DB->Connection));

	// Close it
	mysql_close((MYSQL*)DB->Connection);

	return NULL;
}
*/
