////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Database/Query.h>
#include <Database/MySQL.h>
#include <Database/Default.h>
#include <stdlib.h> // atoi, strtoul

/////////////////////////////////////////////////////////////
/// Makes a query to the database
/////////////////////////////////////////////////////////////
void * Query(char * Query, ...)
{
	struct DataBase * DB = DataBaseGetDefault();

	// Check if the database is avaible
	if (DB && DB->Connection)
	{
		char QueryFormated[0xFF];

		// Argument list
		va_list ArgList;

		// Initialize the argument list
		va_start(ArgList, Query);

		// sprintf arguments on string
		#if PLATFORM_TYPE == PLATFORM_WINDOWS
			vsprintf_s(QueryFormated, 0xFF, Query, ArgList);
		#else
			vsprintf(QueryFormated, Query, ArgList);
		#endif

		// Destroy argument list
		va_end(ArgList);
		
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

		// Make the query
		if (!mysql_query((MYSQL*)DB->Connection, QueryFormated))
		{
			MYSQL_RES * Result = mysql_store_result((MYSQL*)DB->Connection);

			if (Result != NULL && mysql_num_rows(Result))
			{
				return (void*)Result;
			}
		}
	}
	
	// Show error
	MessageError("Query", "Error: %s", mysql_error((MYSQL*)DB->Connection));

	// Close it
	mysql_close((MYSQL*)DB->Connection);

	return NULL;
}

/////////////////////////////////////////////////////////////
/// Get the next result of a query and releases the previous
///	in case of multiple queries
/////////////////////////////////////////////////////////////
void * QueryGetNextResult(void * Result)
{
	struct DataBase * DB = DataBaseGetDefault();

	// Check if the database is avaible
	if (DB && DB->Connection)
	{
		// Release the previous query
		mysql_free_result((MYSQL_RES*)Result);

		// Get next result
		if (!mysql_next_result((MYSQL*)DB->Connection))
		{
			// Store it
			MYSQL_RES * Result = mysql_store_result((MYSQL*)DB->Connection);

			if (Result != NULL && mysql_num_rows(Result))
			{
				return (void*)Result;
			}
		}
	}

	return NULL;
}

/////////////////////////////////////////////////////////////
/// Get the number of rows of the last query result
/////////////////////////////////////////////////////////////
uint32 QueryRowCount(void * Result)
{
	struct DataBase * DB = DataBaseGetDefault();

	// Check if the database is avaible and the query is valid
	if (DB && DB->Connection && Result)
	{
		return (uint32)mysql_num_rows(Result);
	}

	return 0;
}

/////////////////////////////////////////////////////////////
/// Get a row from the last query result
/////////////////////////////////////////////////////////////
void * QueryGetRow(void * Result)
{
	struct DataBase * DB = DataBaseGetDefault();

	// Check if the database is avaible and the query is valid
	if (DB && DB->Connection && Result)
	{
		// Get the row
		MYSQL_ROW Row = mysql_fetch_row((MYSQL_RES*)Result);

		return (void*)Row;
	}

	// Show the error
	MessageError("QueryGet", "Error: Invalid Row");

	return false;
}

/////////////////////////////////////////////////////////////
/// Get the number of colums of the last query result
/////////////////////////////////////////////////////////////
uint32 QueryFieldCount(void * Result)
{
	struct DataBase * DB = DataBaseGetDefault();

	// Check if the database is avaible and the query is valid
	if (DB && DB->Connection && Result)
	{
		return (uint32)mysql_num_fields(Result);
	}

	return 0;
}

/////////////////////////////////////////////////////////////
/// Get the number of colums of the last query result
/////////////////////////////////////////////////////////////
void QueryGetField(void * Row, uint32 Field, uint32 Type, void * Dest)
{
	switch (Type)
	{
		case QUERY_FIELD_TYPE_STR :
		{
			strcpy(Dest, ((MYSQL_ROW)Row)[Field]);
			break;
		}

		case QUERY_FIELD_TYPE_INT32 :
		{
			int32 * Value = (uint32*)Dest;

			*Value = (uint32)atoi(((MYSQL_ROW)Row)[Field]);
			break;
		}

		case QUERY_FIELD_TYPE_UINT32 :
		{
			uint32 * Value = (uint32*)Dest;

			*Value = (uint32)strtoul(((MYSQL_ROW)Row)[Field], NULL, 10);
			break;
		}

		case QUERY_FIELD_TYPE_BOOL :
		{
			bool * Boolean = (bool*)Dest;

			*Boolean = (bool)(atoi(((MYSQL_ROW)Row)[Field]));
			break;
		}
	}
}

/////////////////////////////////////////////////////////////
/// Release a query
/////////////////////////////////////////////////////////////
void QueryRelease(void * Result)
{
	struct DataBase * DB = DataBaseGetDefault();

	// Check if the database is avaible and the query is valid
	if (DB && DB->Connection && Result)
	{
		// Free it
		mysql_free_result((MYSQL_RES*)Result);
	}
}