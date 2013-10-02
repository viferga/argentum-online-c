////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Database/Query.h>
#include <Database/MySQL.h>
#include <Database/Default.h>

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
						 "Error: The program couldn't make a query. %s. Trying to reconnect", mysql_error((MYSQL*)DB->Connection));
			// Close it
			mysql_close((MYSQL*)DB->Connection);

			// Reconnect
			ConnectorInitialize(DB);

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
/// Process the query of database and returns it
/////////////////////////////////////////////////////////////
bool QueryGet(char * QueryResult, void * Result)
{
	struct DataBase * DB = DataBaseGetDefault();

	// Check if the database is avaible
	if (DB && DB->Connection && Result)
	{
		// Get the row
		MYSQL_ROW Row = mysql_fetch_row((MYSQL_RES*)Result);

		if (Row[0] == NULL)
			QueryResult = NULL;
		else
		{
			// Copy the result
			strcpy(QueryResult, (char*)Row[0]);
		}

		// Free it
		mysql_free_result((MYSQL_RES*)Result);

		return true;
	}

	// Show the error
	MessageError("QueryGet", "Error: Invalid Result");

	return false;
}
