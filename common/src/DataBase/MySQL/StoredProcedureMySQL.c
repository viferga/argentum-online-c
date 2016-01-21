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

#include <System/IOHelper.h> // todo: remove this

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define STORED_PROCEDURE_PROTOTYPE_SIZE		0xFF

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
/*
struct StoredProcedureArgumentType
{
	enum StoredProcedureTypeId		Type;	//< Type id
	StoredProcedureArgumentDataType	Data;	//< Data type
};
*/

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

	return FieldTypesMapping[TypeId];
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

			PrototypeArgs[Iterator - 2] = '\0';
		}
		else
		{
			PrototypeArgs[0] = '\0';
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
/// Makes a procedure call to the database
/////////////////////////////////////////////////////////////
void * StoredProcedureCall(char * Name, struct StoredProcedureArgumentType * Params, uinteger Count)
{
	struct DataBase * DB = DataBaseGetDefault();

	if (DB && DB->Connection)
	{


		return NULL;
	}

	return NULL;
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
