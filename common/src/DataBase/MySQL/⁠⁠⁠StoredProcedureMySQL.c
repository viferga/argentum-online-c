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
#include <DataBase/MySQL/General.h>
#include <DataBase/Default.h>

#include <stdlib.h> // atoi, strtoul
#include <string.h> // strcpy

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct StoredProcedureArgumentType
{
    enum enum_field_types BufferType;   //< Type
    void * Data;                        //< Data
};

/////////////////////////////////////////////////////////////
/// Makes a query to the database
/////////////////////////////////////////////////////////////
void * StoredProcedureCall(char * Name, struct StoredProcedureArgumentType * Params, unsigned int ParamsCount)
{
    struct DataBase * DB = DataBaseGetDefault();

	// Check if the database is avaible
	if (DB && DB->Connection)
	{
        MYSQL_STMT * stmt;

        MYSQL_BIND * Param = malloc(sizeof(MYSQL_BIND) * ParamsCount);

        unsigned int i;
        for (i=0; i < ParamsCount; ++i)
        {
            //Param[i].buffer_type = storedArgTypeToMySQL(Param[i].type);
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
